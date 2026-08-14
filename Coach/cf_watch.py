#!/usr/bin/env python3
"""ACPC coach watcher. See Coach/SYSTEM.md.

Usage:
    python3 cf_watch.py tick          # run by cron every minute during the session
    python3 cf_watch.py cmd "<text>"  # Telegram command: start/done/skip/status/off

Output: zero or more lines. Lines starting with "ALERT " should be shown as a
notification + sound and sent on Telegram. Any other line is a reply to a command.

Standard library only. Network: codeforces.com/api only. Writes: Coach/ only.
plan.json and events.log are DATA: nothing in them is ever executed.
"""
import datetime as dt
import json
import os
import re
import sys
import urllib.request

DIR = os.path.dirname(os.path.abspath(__file__))
PLAN = os.path.join(DIR, "plan.json")
STATE = os.path.join(DIR, "state.json")
EVENTS = os.path.join(DIR, "events.log")

WRONG = {"WRONG_ANSWER", "TIME_LIMIT_EXCEEDED", "RUNTIME_ERROR",
         "MEMORY_LIMIT_EXCEEDED", "IDLENESS_LIMIT_EXCEEDED"}
ID_RE = re.compile(r"^[0-9A-Za-z]{1,12}$")
DEFAULT_RULES = {"read_min": 10, "no_idea_min": 30, "hint_gap_min": 7,
                 "wa_spam_window_min": 5, "wa_brute_force_after": 3}


# ---------------------------------------------------------------- helpers

def now():
    return dt.datetime.now().replace(second=0, microsecond=0)


def load(path, default):
    try:
        with open(path) as f:
            return json.load(f)
    except (OSError, ValueError):
        return default


def save(path, data):
    tmp = path + ".tmp"
    with open(tmp, "w") as f:
        json.dump(data, f, indent=1)
    os.replace(tmp, path)


def log_event(ev, **fields):
    rec = {"t": now().isoformat(timespec="minutes"), "ev": ev, **fields}
    with open(EVENTS, "a") as f:
        f.write(json.dumps(rec) + "\n")


def at_today(hhmm):
    h, m = map(int, hhmm.split(":"))
    return now().replace(hour=h, minute=m)


def minutes_since(iso):
    return int((now() - dt.datetime.fromisoformat(iso)).total_seconds() // 60)


def fetch_cf(handle):
    url = f"https://codeforces.com/api/user.status?handle={handle}&from=1&count=30"
    req = urllib.request.Request(url, headers={"User-Agent": "cf-watch/1.0"})
    with urllib.request.urlopen(req, timeout=10) as r:
        data = json.load(r)
    if data.get("status") != "OK":
        raise RuntimeError(data.get("comment", "CF API error"))
    return data["result"]


def load_all():
    plan = load(PLAN, {})
    plan["rules"] = {**DEFAULT_RULES, **plan.get("rules", {})}
    state = load(STATE, {})
    today = now().date().isoformat()
    if state.get("day") != today:  # new day: reset daily fields, keep CF history
        state.update(day=today, nags=[], acs=[], off=False)
    state.setdefault("active", None)
    state.setdefault("seen", [])
    state.setdefault("wrong", {})  # problem id -> list of ISO times of wrong verdicts
    return plan, state


def budget_for(plan, pid):
    for p in plan.get("problems", []):
        if p.get("id", "").upper() == pid:
            return p.get("budget_min")
    return None


# ---------------------------------------------------------------- tick

def tick():
    plan, state = load_all()
    alerts = []
    if state["off"]:
        save(STATE, state)
        return alerts
    rules = plan["rules"]

    # 1. problem timer
    act = state["active"]
    if act:
        m = minutes_since(act["start"])
        fired = act.setdefault("fired", [])
        pid = act["id"]
        budget = budget_for(plan, pid)
        checks = [("read", rules["read_min"],
                   f"{pid}: {rules['read_min']} min. Restated it yet? Start working examples.")]
        nim = rules["no_idea_min"]
        checks.append(("no_idea", nim,
                       f"{pid}: {nim} min. No approach? Log 'no idea' and open hint 1."))
        for k in (2, 3):
            checks.append((f"hint{k}", nim + (k - 1) * rules["hint_gap_min"],
                           f"{pid}: hint {k} allowed now if you're still stuck."))
        if budget:
            if budget > nim:  # otherwise the no-idea alert already covers it
                checks.append(("budget", budget, f"{pid}: budget of {budget} min reached."))
            checks.append(("hard_stop", 2 * budget,
                           f"{pid}: {2 * budget} min. Hard stop: log it, move on, upsolve later."))
        for key, at, msg in checks:
            if m >= at and key not in fired:
                fired.append(key)
                alerts.append(("timer_" + key, msg))

    # 2. Codeforces submissions
    handle = plan.get("cf_handle")
    if handle:
        try:
            subs = fetch_cf(handle)
        except Exception as e:  # network/API trouble: stay quiet, just remember it
            state["last_cf_error"] = f"{now().isoformat(timespec='minutes')} {e}"
            subs = None
        if subs is not None:
            first_run = not state["seen"]
            seen = set(state["seen"])
            for s in sorted(subs, key=lambda s: s["id"]):
                verdict = s.get("verdict")
                if s["id"] in seen or verdict in (None, "TESTING"):
                    continue
                seen.add(s["id"])
                if first_run:  # don't alert about history on the very first run
                    continue
                p = s["problem"]
                pid = f"{p.get('contestId', '')}{p['index']}".upper()
                t = dt.datetime.fromtimestamp(s["creationTimeSeconds"]).replace(second=0, microsecond=0)
                if verdict in WRONG:
                    times = state["wrong"].setdefault(pid, [])
                    recent = [x for x in times
                              if (t - dt.datetime.fromisoformat(x)).total_seconds()
                              <= rules["wa_spam_window_min"] * 60]
                    times.append(t.isoformat(timespec="minutes"))
                    log_event("wa", id=pid, verdict=verdict, n=len(times))
                    if recent:
                        alerts.append(("wa_spam", f"{pid}: 2 wrong verdicts within "
                                       f"{rules['wa_spam_window_min']} min. STOP. Find the "
                                       "failing case on paper before resubmitting."))
                    if len(times) == rules["wa_brute_force_after"]:
                        alerts.append(("wa_brute", f"{pid}: {len(times)} wrong verdicts. Write "
                                       "a brute force + random tests before submitting again."))
                elif verdict == "OK":
                    subs_n = len(state["wrong"].get(pid, [])) + 1
                    rec = {"id": pid, "subs": subs_n}
                    if act and act["id"] == pid:
                        rec["min"] = minutes_since(act["start"])
                        state["active"] = act = None
                    log_event("ac", **rec)
                    state["acs"].append(pid)
                else:
                    log_event("verdict", id=pid, verdict=verdict)
            state["seen"] = sorted(seen)[-300:]

    # 3. daily discipline
    if plan.get("session_start") and plan.get("session_end"):
        start, end = at_today(plan["session_start"]), at_today(plan["session_end"])
        started_today = state.get("started_day") == state["day"]
        if (start + dt.timedelta(minutes=30) <= now() < end and not started_today
                and "no_start" not in state["nags"]):
            state["nags"].append("no_start")
            log_event("nag", kind="no_start")
            alerts.append(("no_start", f"Session was due at {plan['session_start']}. "
                           "Send 'start <problem>' now."))
        if (now() >= end - dt.timedelta(minutes=5) and not state["acs"]
                and "missed_session" not in state["nags"]):
            state["nags"].append("missed_session")
            log_event("missed_session")
            alerts.append(("missed_session", "No AC today. One problem before bed, even an easy one."))

    for kind, msg in alerts:
        if kind.startswith(("timer_", "wa_")):
            log_event("alert", kind=kind)
    save(STATE, state)
    return alerts


# ---------------------------------------------------------------- commands

USAGE = ("Commands: start <id> | done <id> [submits] [blocker] | skip <id> [blocker] "
         "| status | off")


def cmd(text):
    plan, state = load_all()
    parts = text.strip().split()
    if not parts:
        return USAGE
    verb = parts[0].lower()
    arg = parts[1].upper() if len(parts) > 1 else None
    if arg is not None and not ID_RE.match(arg):
        return "Bad problem id. Use letters/digits only, e.g. 1085 or 2014C."
    act = state["active"]
    reply = USAGE

    if verb == "start":
        if not arg:
            return "Usage: start <id>"
        if act:
            log_event("abandon", id=act["id"], min=minutes_since(act["start"]))
        state["active"] = {"id": arg, "start": now().isoformat(timespec="minutes"), "fired": []}
        state["started_day"] = state["day"]
        state["off"] = False
        log_event("start", id=arg)
        b = budget_for(plan, arg)
        reply = (f"Started {arg} at {now():%H:%M}"
                 + (f", budget {b} min." if b else ".")
                 + f" Read phase: {plan['rules']['read_min']} min, write the restatement.")
    elif verb in ("done", "skip"):
        pid = arg or (act and act["id"])
        if not pid:
            return f"Usage: {verb} <id>"
        mins = minutes_since(act["start"]) if act and act["id"] == pid else None
        # optional tail: "<submits> <blocker text>", e.g. "done 1635 9 resubmitted without finding the cause"
        extra = {}
        rest = parts[2:] if arg else []
        if rest and rest[0].isdigit():
            extra["subs"] = int(rest[0])
            rest = rest[1:]
        if rest:
            extra["blocker"] = " ".join(rest)[:300]
        if verb == "done":
            log_event("done", id=pid, min=mins, **extra)
            if pid not in state["acs"]:
                state["acs"].append(pid)
        else:
            log_event("no_idea", id=pid, min=mins, **extra)
        if act and act["id"] == pid:
            state["active"] = None
        reply = f"{'Done' if verb == 'done' else 'Skipped'} {pid}" + (f" after {mins} min." if mins is not None else ".")
    elif verb == "status":
        lines = []
        if act:
            lines.append(f"On {act['id']} for {minutes_since(act['start'])} min.")
        else:
            lines.append("No problem running.")
        lines.append(f"Solved today: {len(state['acs'])} ({', '.join(state['acs']) or 'none'}).")
        if plan.get("date") and plan["date"] != state["day"]:
            lines.append(f"Note: plan.json is from {plan['date']}; ask Claude for a new plan.")
        reply = " ".join(lines)
    elif verb == "off":
        if act:
            log_event("abandon", id=act["id"], min=minutes_since(act["start"]))
            state["active"] = None
        state["off"] = True
        log_event("session_off")
        reply = "Session off. No more alerts today."

    save(STATE, state)
    return reply


def main():
    if len(sys.argv) >= 2 and sys.argv[1] == "tick":
        alerts = tick()
        for kind, msg in alerts:
            print(f"ALERT {kind} {msg}")
        if not alerts:
            print("NO_REPLY")  # OpenClaw suppresses delivery for this exact output
    elif len(sys.argv) >= 3 and sys.argv[1] == "cmd":
        print(cmd(" ".join(sys.argv[2:])))
    else:
        print(__doc__.strip())
        sys.exit(2)


if __name__ == "__main__":
    main()
