/* =============================================================================
 * 03  CONVEX HULL & FRIENDS     NEEDS: 00_Base.cpp, 01_Lines.cpp, 02_Polygons.cpp
 * -----------------------------------------------------------------------------
 * IN PLAIN WORDS
 *   Convex hull = the rubber band you snap around nails at the points.
 *   Monotone chain: sort points left to right. Walk left->right building the
 *   LOWER chain: whenever the last two kept points and the new one make a
 *   RIGHT turn (or straight, see MODIFY), the middle point is inside -> pop it.
 *   Then walk right->left for the UPPER chain. Glue them.
 *
 *   Rotating calipers: two parallel rulers squeezing the hull. As one edge
 *   advances, the farthest point (the "antipodal" point) only moves forward,
 *   so all antipodal pairs are found in O(n) total (two pointers on a circle).
 *
 * FUNCTIONS
 *   convexHull(pts, keepCollinear)  CCW hull, no repeated first point   O(n log n) [EXACT]
 *   diameter2(hull)                 max squared distance of 2 points    O(n)       [EXACT]
 *   minWidth(hull)                  min distance between 2 parallel support lines  [LD]
 *   closestPair2(pts)               min squared distance of 2 points    O(n log n) [EXACT]
 *   minkowski(A, B)                 {a + b}: convex A, B -> convex sum  O(n+m)     [EXACT]
 *
 * EDGE CASES
 *   !! duplicates: removed inside convexHull (sort + unique).
 *   !! all points equal -> hull of 1 point; all collinear -> hull of 2 points
 *      (keepCollinear = false) or the sorted line of points (true).
 *   !! hull size 1 or 2: area 0, diameter still works, inConvex handles it.
 *   !! "points ON the hull edges" -> keepCollinear = true.          MODIFY
 *   !! squared distances of coords 1e9 = 8e18: fits ll barely. Don't add two.
 *   !! closest pair with duplicate points = 0 (expected, not a bug).
 * ============================================================================= */

vector<P> convexHull(vector<P> pts, bool keepCollinear = false) {
  sort(pts.begin(), pts.end());
  pts.erase(unique(pts.begin(), pts.end()), pts.end());
  int n = pts.size();
  if (n <= 2) return pts;
  // pop while the turn is "bad": right turn always; straight too unless keeping collinear
  auto bad = [&](P a, P b, P c) {
    int s = ccw(a, b, c);
    return keepCollinear ? s < 0 : s <= 0;
  };
  if (keepCollinear) {                                     // all on one line: special case,
    bool allLine = true;                                   // otherwise the points would be
    for (int i = 2; i < n; i++) if (ccw(pts[0], pts[1], pts[i]) != 0) allLine = false;
    if (allLine) return pts;                               // listed twice (there and back)
  }
  vector<P> h(2 * n);
  int k = 0;
  for (int i = 0; i < n; i++) {                            // lower chain, left -> right
    while (k >= 2 && bad(h[k - 2], h[k - 1], pts[i])) k--;
    h[k++] = pts[i];
  }
  for (int i = n - 2, t = k + 1; i >= 0; i--) {            // upper chain, right -> left
    while (k >= t && bad(h[k - 2], h[k - 1], pts[i])) k--; // t: never pop into the lower chain
    h[k++] = pts[i];
  }
  h.resize(k - 1);                                         // last point == first point: drop it
  return h;                                                // CCW, starts at the leftmost-lowest
}

// Squared diameter (farthest pair) of a convex polygon in CCW order (output of convexHull).
T diameter2(const vector<P>& h) {
  int n = h.size();
  if (n == 1) return 0;
  if (n == 2) return dist2(h[0], h[1]);
  T best = 0;
  for (int i = 0, j = 1; i < n; i++) {
    P e = h[(i + 1) % n] - h[i];                           // edge i -> i+1
    // advance j while it gets farther from edge i (bigger triangle area = farther)
    while (cross(e, h[(j + 1) % n] - h[i]) > cross(e, h[j] - h[i])) j = (j + 1) % n;
    best = max({best, dist2(h[i], h[j]), dist2(h[(i + 1) % n], h[j])});
  }
  return best;
}

// Minimum width: the smallest distance between two parallel lines that squeeze the hull.
// The optimum always has one line along a hull edge -> for each edge, farthest point.
ld minWidth(const vector<P>& h) {
  int n = h.size();
  if (n < 3) return 0;
  ld best = 1e30;
  for (int i = 0, j = 1; i < n; i++) {
    P a = h[i], b = h[(i + 1) % n];
    while (cross(b - a, h[(j + 1) % n] - a) > cross(b - a, h[j] - a)) j = (j + 1) % n;
    best = min(best, distLine(h[j], a, b));
  }
  return best;
}

// Closest pair. Sweep left to right keeping points whose x is within the best
// distance d of the current point, stored in a set sorted by y. Only points with
// y in [y - d, y + d] can beat d, and there are O(1) of them.
T closestPair2(vector<P> pts) {
  sort(pts.begin(), pts.end());
  T best = numeric_limits<T>::max();
  auto byY = [](const P& a, const P& b) { return a.y < b.y || (a.y == b.y && a.x < b.x); };
  multiset<P, decltype(byY)> s(byY);
  int left = 0;
  for (int i = 0; i < (int)pts.size(); i++) {
    ld d = sqrtl((ld)best);                                 // current best distance
    while (left < i && pts[i].x - pts[left].x > d) s.erase(s.find(pts[left++]));
    auto it = s.lower_bound(P(pts[i].x, pts[i].y - d));     // first point with y >= y - d
    for (; it != s.end() && it->y <= pts[i].y + d; ++it) best = min(best, dist2(*it, pts[i]));
    s.insert(pts[i]);
  }
  return best;    // n < 2 -> returns max value: check n first
}

// Minkowski sum of two convex CCW polygons: all a + b. Its edges are the edges of A
// and B merged by angle. Start both at their bottom-most (then left-most) point.
vector<P> minkowski(vector<P> A, vector<P> B) {
  auto rotateToBottom = [](vector<P>& v) {
    int k = 0;
    for (int i = 1; i < (int)v.size(); i++)
      if (v[i].y < v[k].y || (v[i].y == v[k].y && v[i].x < v[k].x)) k = i;
    rotate(v.begin(), v.begin() + k, v.end());
  };
  rotateToBottom(A); rotateToBottom(B);
  int n = A.size(), m = B.size();
  A.push_back(A[0]); A.push_back(A[1 % n]);
  B.push_back(B[0]); B.push_back(B[1 % m]);
  vector<P> res;
  int i = 0, j = 0;
  while (i < n || j < m) {
    res.push_back(A[i] + B[j]);
    int c = sgn(cross(A[i + 1] - A[i], B[j + 1] - B[j]));  // which edge turns less?
    if (j >= m || (i < n && c > 0)) i++;
    else if (i >= n || c < 0) j++;
    else { i++; j++; }                                     // parallel edges: take both
  }
  return res;   // may contain collinear points; run convexHull(res) to clean if needed
}
