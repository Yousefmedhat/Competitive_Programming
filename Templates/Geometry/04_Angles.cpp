/* =============================================================================
 * 04  ANGLES, POLAR SORT, ANGULAR SWEEP               NEEDS: 00_Base.cpp
 * -----------------------------------------------------------------------------
 * IN PLAIN WORDS
 *   Polar sort = sort arrows by direction, like a clock hand turning CCW
 *   starting from "east" (the +x axis). We do it WITHOUT atan2 (exact on ints):
 *     1) half(a): 0 if a points into the upper half [0°, 180°), 1 if [180°, 360°).
 *     2) same half -> a comes first if b is CCW from a, i.e. cross(a, b) > 0.
 *   Inside one half, cross decides correctly because the angle between them is < 180°.
 *
 *   Circular trick: angles live on a circle, arrays don't. To handle windows
 *   that wrap past 360°, sort, then append every angle again + 360° (or + 2*pi)
 *   and use two pointers on the doubled array.
 *
 * FUNCTIONS
 *   half(a)                       0 upper half, 1 lower half            [EXACT]
 *   polarLess(a, b)               comparator for sort by direction      [EXACT]
 *   sortAround(pts, c)            sort points by direction seen from c  [EXACT]
 *   sameDir(a, b)                 same direction (not opposite)         [EXACT]
 *   maxInWindow(ang, w)           most angles inside an arc of size w   [LD]
 *   normAngle(t)                  any angle -> [0, 2*pi)                [LD]
 *   halfPlaneCounts(c, pts)       for each point q: how many points are strictly LEFT
 *                                 of the directed line c -> q           O(n log n)
 *
 * EDGE CASES
 *   !! the zero arrow (0,0) has no direction: remove the centre point itself
 *      before sortAround, or polarLess breaks (sort may even crash).
 *   !! two points in the SAME direction from c compare as "equal" in polarLess.
 *      MODIFY: break ties by distance if you need a strict order.
 *   !! opposite directions (180° apart) are in different halves: fine.
 *   !! degrees input: convert with toRad. Integer degrees -> keep integers
 *      (0..359), and use +360 for the wrap: no EPS at all.
 *   !! atan2 angles that should be equal can differ by 1e-18: compare with EPS.
 * ============================================================================= */

int half(P a) { return (sgn(a.y) < 0 || (sgn(a.y) == 0 && sgn(a.x) < 0)) ? 1 : 0; }

bool polarLess(P a, P b) {
  int ha = half(a), hb = half(b);
  if (ha != hb) return ha < hb;                // upper half before lower half
  return sgn(cross(a, b)) > 0;                 // same half: a first if b is CCW of a
  // MODIFY (tie-break same direction by distance):
  //   int c = sgn(cross(a, b)); if (c) return c > 0; return norm2(a) < norm2(b);
}

// sort pts by the direction in which they are seen from c (c itself must NOT be in pts)
void sortAround(vector<P>& pts, P c) {
  sort(pts.begin(), pts.end(), [&](P a, P b) { return polarLess(a - c, b - c); });
}

bool sameDir(P a, P b) { return sgn(cross(a, b)) == 0 && sgn(dot(a, b)) > 0; }

ld normAngle(ld t) {                           // fmodl can return negatives -> fix
  t = fmodl(t, 2 * PI);
  if (t < 0) t += 2 * PI;
  return t;
}

// Largest number of angles (radians, any values) inside one closed arc of size w.
// Sort, double the array with +2pi, two pointers: for each start i, extend j while
// ang[j] - ang[i] <= w.   MODIFY: integer degrees -> vector<int>, +360, no EPS.
int maxInWindow(vector<ld> ang, ld w) {
  int n = ang.size();
  for (ld& a : ang) a = normAngle(a);
  sort(ang.begin(), ang.end());
  for (int i = 0; i < n; i++) ang.push_back(ang[i] + 2 * PI);   // the wrap-around copy
  int best = 0;
  for (int i = 0, j = 0; i < n; i++) {
    if (j < i) j = i;
    while (j + 1 < i + n && ang[j + 1] - ang[i] <= w + EPS) j++;  // never take more than n
    best = max(best, j - i + 1);
  }
  return best;
}

// For every point q in pts (q != c): how many OTHER points of pts lie strictly LEFT
// of the directed line c -> q (i.e. within the open 180° that is CCW from q).
// Polar sort around c, double the array, two pointers. Standard building block for
// counting triangles / quadrilaterals / half-planes in O(n^2 log n) over all c.
// Returns counts in the SORTED order of pts (pts is sorted in place).
vector<int> halfPlaneCounts(P c, vector<P>& pts) {
  sortAround(pts, c);
  int n = pts.size();
  vector<int> cnt(n);
  // walk the sorted circle twice (index k means pts[k % n]); both pointers only move forward
  for (int i = 0, lo = 0, hi = 0; i < n; i++) {
    P q = pts[i] - c;
    if (lo < i + 1) lo = i + 1;
    while (lo < i + n && sameDir(q, pts[lo % n] - c)) lo++;          // skip points in q's exact direction
    if (hi < lo) hi = lo;
    while (hi < i + n && sgn(cross(q, pts[hi % n] - c)) > 0) hi++;   // the strictly-left run
    cnt[i] = hi - lo;
  }
  return cnt;
  // NOTE: points exactly in the same or the opposite direction as q (cross = 0) are
  // NOT counted. MODIFY if the statement counts points ON the line.
}
