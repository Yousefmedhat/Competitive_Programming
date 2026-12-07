/* =============================================================================
 * 02  POLYGONS                          NEEDS: 00_Base.cpp, 01_Lines.cpp above it
 * -----------------------------------------------------------------------------
 * IN PLAIN WORDS
 *   A polygon = vector<P> of its corners in walking order. The edge after the
 *   last corner goes back to the first: always use poly[(i + 1) % n].
 *   simple polygon   edges don't cross each other.
 *   convex polygon   every corner turns the same way (no "dents").
 *   CCW polygon      walking the corners, the inside is on your LEFT.
 *
 *   SHOELACE (area): sum cross(p[i], p[i+1]) over all edges = 2 * signed area.
 *     Each term is the signed area of the triangle (origin, p[i], p[i+1]); the
 *     parts outside the polygon cancel. Positive = CCW order, negative = CW.
 *
 * FUNCTIONS
 *   area2(poly)            2 * SIGNED area (exact for ints)      [EXACT]
 *   area(poly)             |area|                                [LD]
 *   makeCCW(poly)          reverse if clockwise                  [EXACT]
 *   perimeter(poly)                                              [LD]
 *   inPolygon(poly,p)      1 inside, 0 on boundary, -1 outside. ANY simple polygon, O(n)  [EXACT]
 *   inConvex(poly,p)       same answer, CONVEX CCW only, O(log n)                         [EXACT]
 *   isConvex(poly)                                               [EXACT]
 *   centroid(poly)         centre of mass of the AREA            [LD]
 *   boundaryLattice(poly)  # integer points on the edges         [EXACT, ll]
 *   interiorLattice(poly)  # integer points strictly inside (Pick)  [EXACT, ll]
 *   cutPolygon(poly,a,b)   the part LEFT of line a->b (convex)   [LD]
 *   convexIntersect(P,Q)   intersection of two convex polygons   [LD]
 *
 * EDGE CASES
 *   !! area2 is signed. Forgetting abs() gives a negative area for CW input.
 *   !! n < 3, repeated corners, 3 collinear corners: area 0 or a "flat" polygon.
 *      inConvex needs a STRICTLY convex CCW polygon (run the hull first).
 *   !! boundary points: decide if "inside" includes the boundary (0 result).
 *   !! Pick's theorem needs INTEGER corners and a simple polygon.
 *   !! integer coords up to 1e9: area2 terms ~2e18, the SUM of n terms can
 *      overflow ll -> subtract poly[0] from every point first (keeps terms small),
 *      or sum in __int128.
 * ============================================================================= */

T area2(const vector<P>& p) {
  T s = 0;
  int n = p.size();
  for (int i = 0; i < n; i++) s += cross(p[i], p[(i + 1) % n]);  // shoelace term per edge
  return s;                    // > 0 CCW,  < 0 CW,  = 0 degenerate
}
ld area(const vector<P>& p) { return fabsl((ld)area2(p)) / 2; }
void makeCCW(vector<P>& p) { if (sgn(area2(p)) < 0) reverse(p.begin(), p.end()); }

ld perimeter(const vector<P>& p) {
  ld s = 0;
  int n = p.size();
  for (int i = 0; i < n; i++) s += dist(p[i], p[(i + 1) % n]);
  return s;
}

// Point in ANY simple polygon (CW or CCW).  1 inside, 0 on the boundary, -1 outside.
// Idea (ray casting): shoot a ray from p to the right. Every time it crosses an
// edge you switch inside <-> outside. Odd number of crossings = inside.
// Counting rule that avoids double-counting a vertex hit by the ray: an edge
// counts if it goes from "y <= p.y" to "y > p.y" (half-open), and p is on the
// correct side of it (so the crossing is to the RIGHT of p).
int inPolygon(const vector<P>& poly, P p) {
  int n = poly.size();
  bool in = false;
  for (int i = 0; i < n; i++) {
    P a = poly[i], b = poly[(i + 1) % n];
    if (onSegment(p, a, b)) return 0;                      // on an edge: boundary
    bool aBelow = sgn(a.y - p.y) <= 0, bBelow = sgn(b.y - p.y) <= 0;
    if (aBelow && !bBelow && ccw(a, b, p) > 0) in = !in;   // upward edge, p on its left
    if (!aBelow && bBelow && ccw(a, b, p) < 0) in = !in;   // downward edge, p on its right
  }
  return in ? 1 : -1;
}

// Point in a STRICTLY CONVEX polygon given in CCW order, O(log n).
// Idea: from corner 0 the other corners fan out like slices of a pizza.
// Binary search finds the slice (triangle 0, i, i+1) that p falls into,
// then one orientation test against the outer edge i -> i+1 decides.
int inConvex(const vector<P>& c, P p) {
  int n = c.size();
  if (n < 3) {                                             // degenerate: point or segment
    if (n == 1) return c[0] == p ? 0 : -1;
    if (n == 2) return onSegment(p, c[0], c[1]) ? 0 : -1;
    return -1;
  }
  if (ccw(c[0], c[1], p) < 0 || ccw(c[0], c[n - 1], p) > 0) return -1;  // outside the whole fan
  int lo = 1, hi = n - 1;                                  // find slice: last lo with p left of (c0 -> c[lo])
  while (hi - lo > 1) {
    int mid = (lo + hi) / 2;
    if (ccw(c[0], c[mid], p) >= 0) lo = mid; else hi = mid;
  }
  int s = ccw(c[lo], c[lo + 1], p);                        // the outer edge of the slice
  if (s < 0) return -1;
  if (s == 0) return 0;                                    // on that outer edge
  if (lo == 1 && ccw(c[0], c[1], p) == 0) return 0;        // on the first edge from c0
  if (lo + 1 == n - 1 && ccw(c[0], c[n - 1], p) == 0) return 0;  // on the last edge into c0
  return 1;
}

// Convex: all turns have the same sign.  MODIFY: allowCollinear = false makes a
// straight 180° corner count as NOT convex ("all interior angles < 180").
bool isConvex(const vector<P>& p, bool allowCollinear = true) {
  int n = p.size(), pos = 0, neg = 0;
  if (n < 3) return false;
  for (int i = 0; i < n; i++) {
    int s = ccw(p[i], p[(i + 1) % n], p[(i + 2) % n]);
    if (s > 0) pos++;
    if (s < 0) neg++;
    if (s == 0 && !allowCollinear) return false;
  }
  return !(pos && neg);   // NOTE: a self-intersecting star also has all-same turns
}                         // if it winds twice; inputs are usually simple.

// Centroid (centre of mass of the filled area). Split into triangles (origin, p[i], p[i+1]):
// each has centroid (p[i]+p[i+1])/3 and signed weight cross(p[i], p[i+1]).
P centroid(const vector<P>& p) {
  ld cx = 0, cy = 0, A = 0;
  int n = p.size();
  for (int i = 0; i < n; i++) {
    P a = p[i], b = p[(i + 1) % n];
    ld w = cross(a, b);
    A += w;
    cx += (a.x + b.x) * w;
    cy += (a.y + b.y) * w;
  }
  return P(cx / (3 * A), cy / (3 * A));     // A == 0 (flat polygon) -> division by zero!
}

// Integer points ON the boundary: the segment (0,0)->(dx,dy) passes through
// gcdll(|dx|,|dy|) + 1 lattice points; each edge contributes gcd (not counting its start twice).
ll boundaryLattice(const vector<P>& p) {
  ll b = 0;
  int n = p.size();
  for (int i = 0; i < n; i++) {
    P d = p[(i + 1) % n] - p[i];
    b += gcdll(llabs((ll)d.x), llabs((ll)d.y));
  }
  return b;
}
// Pick's theorem: Area = I + B/2 - 1   ->   I = (2*Area - B + 2) / 2.
ll interiorLattice(const vector<P>& p) {
  ll A2 = llabs((ll)area2(p));
  return (A2 - boundaryLattice(p) + 2) / 2;
}

// Keep the part of polygon `poly` that lies LEFT of (or on) the directed line a->b.
// Walk the edges: keep corners on the left; where an edge crosses the line,
// add the crossing point. Exact for CONVEX input. (For a non-convex polygon the
// result can be several pieces glued by zero-width bridges: area is still right.)
// MODIFY: keep the RIGHT side -> call cutPolygon(poly, b, a).
vector<P> cutPolygon(const vector<P>& poly, P a, P b) {
  vector<P> res;
  int n = poly.size();
  for (int i = 0; i < n; i++) {
    P cur = poly[i], nxt = poly[(i + 1) % n];
    int sc = side(a, b, cur), sn = side(a, b, nxt);
    if (sc >= 0) res.push_back(cur);                       // current corner is kept
    if (sc * sn < 0) {                                     // edge crosses the line strictly
      P o; lineLine(a, b, cur, nxt, o);
      res.push_back(o);
    }
  }
  return res;                                              // may have < 3 points = empty
}

// Intersection of two CONVEX polygons (both CCW): cut P by every edge of Q. O(n*m).
// For many half-planes use 06_HalfPlanes.cpp (O(n log n)).
vector<P> convexIntersect(vector<P> A, const vector<P>& B) {
  int m = B.size();
  for (int i = 0; i < m && !A.empty(); i++) A = cutPolygon(A, B[i], B[(i + 1) % m]);
  return A;
}
