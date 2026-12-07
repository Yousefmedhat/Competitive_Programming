/* =============================================================================
 * 00  BASE — the point struct every other geometry file uses
 * -----------------------------------------------------------------------------
 * IN PLAIN WORDS
 *   A point (x, y) and an arrow ("vector") from the origin to (x, y) are the
 *   SAME struct. b - a = the arrow that walks from a to b.
 *   Two products do almost all the work:
 *     dot(a, b)   = |a||b|cos(angle)  -> "how much do they point the same way?"
 *                   > 0 angle < 90°,  = 0 exactly 90°,  < 0 angle > 90°
 *     cross(a, b) = |a||b|sin(angle)  -> "is b to the LEFT or RIGHT of a?"
 *                   > 0 b is counter-clockwise (left turn) from a
 *                   = 0 parallel (same or opposite direction)
 *                   < 0 b is clockwise (right turn) from a
 *                   |cross| = area of the parallelogram the two arrows span.
 *
 * WORDS USED IN EVERY FILE
 *   CCW   counter-clockwise = left turn = the way maths measures angles.
 *   CW    clockwise = right turn.
 *   EPS   "epsilon": a tiny tolerance. Doubles are never exact, so we treat
 *         |x| <= EPS as zero. sgn(x) returns -1 / 0 / +1 using that rule.
 *   T     the coordinate type (long double by default, long long in exact mode).
 *   ld    long double.  ll  long long.
 *   collinear  three or more points on one straight line.
 *   degenerate a shape that collapsed (zero-length segment, zero-area triangle,
 *              polygon with < 3 points, circle with r = 0).
 *
 * CHOOSING THE TYPE  (MODIFY HERE 1)                      see README §3
 *   | input coords | what you output                | use                     |
 *   |--------------|--------------------------------|-------------------------|
 *   | integers     | yes/no, counts, 2*area         | typedef ll T  (EXACT)   |
 *   | integers     | lengths, intersection points   | typedef ld T  (default) |
 *   | decimals     | anything                       | typedef ld T            |
 *   In ll mode every function tagged [EXACT] is exact (no EPS at all, sgn
 *   compares with 0 because EPS < 1). Functions tagged [LD] build new points
 *   with division/sqrt: in ll mode they silently TRUNCATE -> wrong. Use ld.
 *
 * CHOOSING EPS  (MODIFY HERE 2)
 *   | coordinates up to | values you compare are about | EPS            |
 *   |-------------------|------------------------------|----------------|
 *   | 1e3               | lengths / areas ~1e6         | 1e-9           |
 *   | 1e4 .. 1e6        | cross products ~1e12         | 1e-9 .. 1e-7   |
 *   | 1e9 (integers!)   | cross ~1e18                  | switch to ll T |
 *   Rule: EPS must be bigger than the rounding noise (~1e-18 * biggest value)
 *   and smaller than the smallest real difference that matters.
 *
 * OVERFLOW TABLE (ll max ~ 9.2e18)                                README §4
 *   coords |c| <= C  ->  differences <= 2C,  cross/dot <= 2*(2C)^2 = 8C^2
 *   C = 1e9  -> 8e18   fits ll (just!)      C = 2e9 -> 3.2e19  OVERFLOWS -> __int128
 *   one more multiply (e.g. cross * cross, or dot * |v|^2) -> C^4 -> __int128
 *   !! the bound is on EVERY point you feed in, also the ones you BUILD
 *      (a - step, midpoints*2, reflected points): those can be 2-3x bigger.
 *   long double (80-bit on judges/x86) stores integers EXACTLY up to 2^64 ~1.8e19.
 *   !! Apple Silicon Macs: long double == double (only 53 bits, ~9e15 exact).
 *      Your local answers can differ from the judge. Exact checks: use ll.
 *
 * COMPLEXITY: everything here is O(1).
 * ============================================================================= */
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cmath>
#include <vector>
#include <deque>
#include <set>
#include <map>
#include <string>
#include <algorithm>
#include <numeric>
#include <random>
#include <chrono>
#include <functional>
#include <sstream>
#include <limits>
#include <climits>
using namespace std;
typedef long long ll;
typedef long double ld;

typedef ld T;                      // MODIFY HERE 1: ld (default) or ll (exact mode)
const ld EPS = 1e-9;               // MODIFY HERE 2: see the EPS table above
const ld PI = acosl(-1.0L);        // never type 3.14159; acos(-1) is pi to full precision

// sign with tolerance: -1, 0, +1.  In ll mode (EPS < 1) this is an exact sign.
int sgn(ld x) { return (x > EPS) - (x < -EPS); }

struct P {
  T x, y;
  P(T x = 0, T y = 0) : x(x), y(y) {}
  P operator+(P o) const { return P(x + o.x, y + o.y); }   // move by an arrow
  P operator-(P o) const { return P(x - o.x, y - o.y); }   // arrow from o to *this
  P operator*(T k) const { return P(x * k, y * k); }       // stretch the arrow
  P operator/(T k) const { return P(x / k, y / k); }       // [LD] shrink (k != 0!)
  // equality WITH tolerance: two doubles that differ by 1e-15 are "the same point"
  bool operator==(P o) const { return sgn(x - o.x) == 0 && sgn(y - o.y) == 0; }
  bool operator!=(P o) const { return !(*this == o); }
  // sort order: by x, then by y (left-to-right, bottom-to-top). Used by hull, unique.
  // !! with EPS this is not a perfect sort order if DIFFERENT points are closer than EPS
  //    (never happens with integer or few-decimal input). Exact mode (ll) is always fine.
  bool operator<(P o) const {
    if (sgn(x - o.x) != 0) return x < o.x;
    return sgn(y - o.y) < 0;
  }
};
istream& operator>>(istream& in, P& p) { return in >> p.x >> p.y; }
ostream& operator<<(ostream& out, P p) { return out << "(" << p.x << ", " << p.y << ")"; }

T dot(P a, P b)   { return a.x * b.x + a.y * b.y; }   // [EXACT]
T cross(P a, P b) { return a.x * b.y - a.y * b.x; }   // [EXACT]
// orient(a,b,c) = cross of (b-a) and (c-a): >0 c is LEFT of a->b (a,b,c turn CCW),
// <0 RIGHT (CW), =0 the three points are collinear.         [EXACT]
T orient(P a, P b, P c) { return cross(b - a, c - a); }
int ccw(P a, P b, P c) { return sgn(orient(a, b, c)); }      // the sign only

T  norm2(P a) { return dot(a, a); }                  // squared length  [EXACT]
ld len(P a)   { return sqrtl((ld)norm2(a)); }        // length          [LD]
T  dist2(P a, P b) { return norm2(a - b); }          // squared distance: compare THESE, not dist
ld dist(P a, P b)  { return len(a - b); }
P  perp(P a) { return P(-a.y, a.x); }                // rotate +90° (CCW). Exact. -perp = rotate -90°.
P  unit(P a) { ld l = len(a); return P(a.x / l, a.y / l); }   // [LD] length-1 arrow. a must not be (0,0)!
// rotate the arrow a by angle t (RADIANS) counter-clockwise around the origin  [LD]
P  rot(P a, ld t) { ld c = cosl(t), s = sinl(t); return P(a.x * c - a.y * s, a.x * s + a.y * c); }
// rotate point p around centre c: move c to origin, rotate, move back   [LD]
P  rotAround(P p, P c, ld t) { return c + rot(p - c, t); }

// ---- angles ---------------------------------------------------------------
ld toRad(ld deg) { return deg * PI / 180; }
ld toDeg(ld rad) { return rad * 180 / PI; }
// direction of the arrow a, in [0, 2*pi).  atan2 alone gives (-pi, pi] -> shift negatives.
ld angleOf(P a) { ld t = atan2l((ld)a.y, (ld)a.x); if (t < 0) t += 2 * PI; return t; }
// smallest angle between two arrows, in [0, pi]. atan2(|cross|, dot) is accurate
// even for tiny angles (acos(dot/|a||b|) is NOT near 0 and pi, and needs clamping).
ld angleBetween(P a, P b) { return atan2l(fabsl((ld)cross(a, b)), (ld)dot(a, b)); }
// angle you turn CCW to go from direction a to direction b, in [0, 2*pi)
ld ccwAngle(P a, P b) { ld t = atan2l((ld)cross(a, b), (ld)dot(a, b)); if (t < 0) t += 2 * PI; return t; }
// angle at vertex b in the corner a-b-c, in [0, pi]
ld angleAt(P a, P b, P c) { return angleBetween(a - b, c - b); }

// gcd of two integers. Own version on purpose: std::gcd needs C++17, and Apple
// clang without -std=c++17 says "use of undeclared identifier 'gcd'".
ll gcdll(ll a, ll b) { a = llabs(a); b = llabs(b); while (b) { ll t = a % b; a = b; b = t; } return a; }

// ---- safe math --------------------------------------------------------------
// sqrt/acos/asin of a value that should be 0 or 1 but came out as -1e-17 or 1.0000000001
// returns NaN. Clamp first.
ld safeSqrt(ld x) { return sqrtl(max((ld)0, x)); }
ld safeAcos(ld x) { return acosl(max((ld)-1, min((ld)1, x))); }
ld safeAsin(ld x) { return asinl(max((ld)-1, min((ld)1, x))); }

// ---- printing ------------------------------------------------------------------
// prints x with d decimals and never prints "-0.000000" (judges may reject it)
void printLd(ld x, int d = 9) {
  if (fabsl(x) < 0.5L * powl(10.0L, -d)) x = 0;   // anything that rounds to zero -> +0
  cout << fixed << setprecision((int)d) << x;
}

// ---- when ll overflows (see OVERFLOW TABLE) -----------------------------------
// !! 32-BIT JUDGES (e.g. Codeforces "GNU G++ 32 bit") have NO __int128: the line
//    "typedef __int128" alone is a compile error that breaks the WHOLE file.
//    Always submit with a 64-bit compiler (e.g. GNU G++20 64 bit). The guard below
//    keeps the template compiling either way.
#ifdef __SIZEOF_INT128__
typedef __int128 lll;   // cast BEFORE multiplying: (lll)a * b, not (lll)(a * b).
#endif                  // cin/cout can't read/print it: read ll, print as ll if it fits.

// sign of a*b - c*d, EXACT for any ll values, no __int128 needed (works on 32-bit too).
// How: compare signs first; if equal, compare |a||b| with |c||d| as 128-bit numbers
// built from 32-bit halves (schoolbook multiplication, like on paper with 2 "digits").
typedef unsigned long long ull;
void mulU(ull a, ull b, ull& hi, ull& lo) {          // a * b = hi * 2^64 + lo
  const ull M = 0xffffffffULL;
  ull a0 = a & M, a1 = a >> 32, b0 = b & M, b1 = b >> 32;
  ull p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
  ull mid = (p00 >> 32) + (p01 & M) + (p10 & M);     // carries into the upper half
  lo = (p00 & M) | (mid << 32);
  hi = p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32);
}
int prodCmp(ll a, ll b, ll c, ll d) {
  int s1 = (a > 0) - (a < 0), s2 = (c > 0) - (c < 0);
  s1 *= (b > 0) - (b < 0);  s2 *= (d > 0) - (d < 0);  // sign of each product
  if (s1 != s2) return s1 > s2 ? 1 : -1;
  if (s1 == 0) return 0;                              // both products are 0
  auto mag = [](ll x) { return x < 0 ? 0ULL - (ull)x : (ull)x; };   // |x| (safe for LLONG_MIN)
  ull h1, l1, h2, l2;
  mulU(mag(a), mag(b), h1, l1);
  mulU(mag(c), mag(d), h2, l2);
  int m = (h1 != h2) ? (h1 > h2 ? 1 : -1) : (l1 != l2 ? (l1 > l2 ? 1 : -1) : 0);
  return s1 > 0 ? m : -m;                             // both negative: bigger size = smaller value
}
int crossSign128(ll ax, ll ay, ll bx, ll by) { return prodCmp(ax, by, ay, bx); }   // sign of cross
