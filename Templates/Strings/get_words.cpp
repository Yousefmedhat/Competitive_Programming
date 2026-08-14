/* =============================================================================
 * STRING UTILITIES — splitting and reading lines
 * -----------------------------------------------------------------------------
 * Small helpers, not algorithms. The ones you forget the exact syntax for at
 * 2am and waste five minutes on.
 *
 * GOTCHA THAT COSTS REAL TIME
 *   Mixing `cin >> x` with `getline(cin, line)` leaves the newline in the
 *   buffer, so the next getline returns an EMPTY string. Fix it with
 *   `cin.ignore()` after the last `>>`, or use consumeLine() below.
 * ============================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

// Split on any whitespace (spaces, tabs, newlines). Empty tokens are skipped.
vector<string> get_words(const string &str) {
    vector<string> ret;
    string word;
    stringstream ss(str);
    while (ss >> word) ret.push_back(word);
    return ret;
}

// Split on a specific delimiter. Unlike get_words, this KEEPS empty fields,
// so "a,,b" gives {"a", "", "b"} — which is usually what CSV-ish input wants.
vector<string> split(const string &str, char delim) {
    vector<string> ret;
    string cur;
    stringstream ss(str);
    while (getline(ss, cur, delim)) ret.push_back(cur);
    return ret;
}

// Join back together with a separator.
string join(const vector<string> &parts, const string &sep) {
    string ret;
    for (size_t i = 0; i < parts.size(); i++) {
        if (i) ret += sep;
        ret += parts[i];
    }
    return ret;
}

// Call after `cin >> something` and before your first getline().
void consumeLine() { cin.ignore(10000000, '\n'); }

/* ------------------------------- DEMO ---------------------------------------
 * Delete everything below this line when pasting into a solution.
 * --------------------------------------------------------------------------- */
int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string line = "  the   quick brown\tfox  ";
    vector<string> w = get_words(line);
    cout << "get_words(\"" << line << "\") -> " << w.size() << " tokens:\n  ";
    for (size_t i = 0; i < w.size(); i++) cout << '[' << w[i] << ']';
    cout << "\n\n";

    string csv = "a,,b,c";
    vector<string> parts = split(csv, ',');
    cout << "split(\"" << csv << "\", ',') -> " << parts.size() << " fields:\n  ";
    for (size_t i = 0; i < parts.size(); i++) cout << '[' << parts[i] << ']';
    cout << "\n  (note the empty field is kept)\n\n";

    cout << "join(...) -> " << join(w, "-") << "\n";

    return 0;
}
