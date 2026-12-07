/* =============================================================================
 * 01  LINES, SEGMENTS, RAYS                       NEEDS: 00_Base.cpp above it
 * -----------------------------------------------------------------------------
 * IN PLAIN WORDS
 *   Every line-ish thing is "start at A, walk along arrow v = B - A":
 *        point(t) = A + t * v
 *   The ONLY difference between them is which t you allow:
 *   | object   | allowed t     | picture             |
 *   |----------|---------------|---------------------|
 *   | segment  | 0 <= t <= 1   | A-------B           |
 *   | ray      | t >= 0        | A-------B------->   |
 *   | line     | any t         | <---A-------B---->  |
 *   So: compute t (and s for the other object), then check the range you need.
 *
 * FUNCTIONS                                      tag
 *   side(a,b,p)            -1 right / 0 on / +1 left of line a->b   [EXACT]
 *   onSegment(p,a,b)       p lies on segment ab (endpoints count)   [EXACT]
 *   segIntersects(a,b,c,d) do segments touch at all?                [EXACT]
 *   segProperCross(a,b,c,d) cross at ONE interior point only        [EXACT]
 *   intersectParams(..)    t, s of two lines (the general tool)     [LD]
 *   lineLine(a,b,c,d,out)  intersection point of two LINES          [LD]
 *   segSegPoints(a,b,c,d)  0, 1 or 2 points (2 = overlap's ends)    [LD]
 *   project(p,a,b)         foot of perpendicular from p on LINE     [LD]
 *   projectSeg(p,a,b)      closest point to p ON THE SEGMENT [a,b]  [LD]
 *   reflect(p,a,b)         mirror image of p across the line        [LD]
 *   distLine / distSeg / distRay / distSegSeg                       [LD]
 *   lineEq(a,b,A,B,C)      A*x + B*y + C = 0 through a,b            [EXACT]
 *   dirKey(dx,dy)          canonical direction (for counting slopes) [EXACT, ll]
 *
 * EDGE CASES (check every one against the statement!)
 *   !! a == b  -> the "line" has no direction. v = 0, every division by |v|^2
 *      or cross(v,w) is 0/0 = NaN. Statements often guarantee a != b; if not,
 *      treat it as a point.
 *   !! parallel lines -> cross(v, w) = 0 -> no single intersection (none, or the
 *      same line = infinitely many). lineLine returns 0 / -1 for these.
 *   !! touching at an endpoint: segIntersects says YES. If the statement says
 *      "crossing" / "strictly", use segProperCross instead.          MODIFY
 *   !! collinear overlapping segments: segIntersects YES, segSegPoints returns
 *      the 2 end points of the shared piece.
 *   !! yes/no questions on INTEGER input: use only [EXACT] functions in ll mode.
 *   !! never use y = m*x + k: vertical lines have m = infinity.
 * ============================================================================= */

// which side of the directed line a->b is p on?  +1 left, -1 right, 0 on the line
int side(P a, P b, P p) { return sgn(orient(a, b, p)); }

// p on segment [a,b] (endpoints included)?
// 1) collinear: cross = 0.  2) between: arrows p->a and p->b point opposite ways,
//    so their dot is <= 0 (= 0 when p is an endpoint).
bool onSegment(P p, P a, P b) {
  return sgn(orient(a, b, p)) == 0 && sgn(dot(a - p, b - p)) <= 0;
}

// Do closed segments [a,b] and [c,d] share at least one point?
bool segIntersects(P a, P b, P c, P d) {
  int d1 = ccw(a, b, c), d2 = ccw(a, b, d);     // where are c and d relative to line ab?
  int d3 = ccw(c, d, a), d4 = ccw(c, d, b);     // where are a and b relative to line cd?
  if (d1 * d2 < 0 && d3 * d4 < 0) return true;  // strictly on opposite sides, both ways: X shape
  // otherwise they can only meet if an endpoint lies ON the other segment
  // (covers touching "T" shapes and collinear overlaps)
  return onSegment(c, a, b) || onSegment(d, a, b) || onSegment(a, c, d) || onSegment(b, c, d);
}
// Proper crossing: one common point, interior to BOTH segments (no touching, no overlap).
bool segProperCross(P a, P b, P c, P d) {
  return ccw(a, b, c) * ccw(a, b, d) < 0 && ccw(c, d, a) * ccw(c, d, b) < 0;
}

// THE GENERAL TOOL. Lines  a + t*v  and  c + s*w  (v = b-a, w = d-c).
// Returns false if parallel (cross(v,w) = 0). Otherwise fills t and s.
// Derivation: a + t v = c + s w. Cross both sides with w: cross(a,w) + t cross(v,w)
// = cross(c,w)  ->  t = cross(c - a, w) / cross(v, w). Same idea with v gives s.
// Then check the ranges you need (table at the top):
//   segment-segment: 0<=t<=1 && 0<=s<=1     ray(a,v)-segment: t>=0 && 0<=s<=1
//   line-segment:    0<=s<=1                use -EPS / 1+EPS so endpoints count.
bool intersectParams(P a, P v, P c, P w, ld& t, ld& s) {
  ld den = cross(v, w);
  if (sgn(den) == 0) return false;               // parallel (or same) lines
  t = (ld)cross(c - a, w) / den;
  s = (ld)cross(c - a, v) / den;
  return true;
}

// Intersection of LINE ab and LINE cd.
// returns 1 (one point, stored in out), 0 (parallel, never meet), -1 (same line).
int lineLine(P a, P b, P c, P d, P& out) {
  P v = b - a, w = d - c;
  if (sgn(cross(v, w)) == 0)
    return sgn(orient(a, b, c)) == 0 ? -1 : 0;   // parallel: same line iff c is on line ab
  ld t = (ld)cross(c - a, w) / cross(v, w);
  out = a + v * t;
  return 1;
}

// All common points of SEGMENTS [a,b] and [c,d]:
//   {}        no contact
//   {p}       one point (crossing or touching)
//   {p, q}    they overlap on the piece p..q (collinear case)
vector<P> segSegPoints(P a, P b, P c, P d) {
  if (segProperCross(a, b, c, d)) { P o; lineLine(a, b, c, d, o); return {o}; }
  vector<P> s;                                   // otherwise: collect endpoints lying on the other one
  if (onSegment(c, a, b)) s.push_back(c);
  if (onSegment(d, a, b)) s.push_back(d);
  if (onSegment(a, c, d)) s.push_back(a);
  if (onSegment(b, c, d)) s.push_back(b);
  sort(s.begin(), s.end());
  s.erase(unique(s.begin(), s.end()), s.end());  // the same point may be found twice
  return s;                                      // size 0, 1 or 2
}

// Foot of the perpendicular from p onto LINE ab (a != b).
// t = how far along v the shadow of p falls: t = dot(p - a, v) / |v|^2.
P project(P p, P a, P b) {
  P v = b - a;
  ld t = (ld)dot(p - a, v) / norm2(v);
  return a + v * t;
}
// Closest point to p on the SEGMENT [a,b]. Same t as project, but the point can't
// leave the segment, so clamp t into [0,1]: t < 0 -> a, t > 1 -> b.
//   | t from project | closest point on segment |
//   | t < 0          | a (p is "behind" a)      |
//   | 0 <= t <= 1    | the foot, a + t*v        |
//   | t > 1          | b (p is "past" b)        |
// MODIFY: RAY from a through b -> t = max(0, t) only (no upper limit).
P projectSeg(P p, P a, P b) {
  P v = b - a;
  if (sgn(norm2(v)) == 0) return a;              // degenerate segment (a == b): it IS the point a
  ld t = (ld)dot(p - a, v) / norm2(v);
  t = max((ld)0, min((ld)1, t));
  return a + v * t;
}
// distSeg(p, a, b) == dist(p, projectSeg(p, a, b)).

// Mirror p across LINE ab: go to the foot, then the same distance again.
P reflect(P p, P a, P b) { return project(p, a, b) * 2 - p; }

// Distance from p to the LINE ab = parallelogram area / base length.
ld distLine(P p, P a, P b) { return fabsl((ld)orient(a, b, p)) / len(b - a); }
// Distance from p to the SEGMENT [a,b]: clamp t into [0,1] (nearest point can't leave the segment).
ld distSeg(P p, P a, P b) {
  P v = b - a;
  if (sgn(norm2(v)) == 0) return dist(p, a);     // degenerate segment = a point
  ld t = (ld)dot(p - a, v) / norm2(v);
  t = max((ld)0, min((ld)1, t));                 // MODIFY: ray -> t = max(0, t) only
  return len(p - (a + v * t));
}
ld distRay(P p, P a, P b) {                      // ray from a through b
  P v = b - a;
  ld t = max((ld)0, (ld)dot(p - a, v) / norm2(v));
  return len(p - (a + v * t));
}
// Distance between SEGMENTS: 0 if they touch, else the best of 4 endpoint-to-segment distances.
ld distSegSeg(P a, P b, P c, P d) {
  if (segIntersects(a, b, c, d)) return 0;
  return min({distSeg(a, c, d), distSeg(b, c, d), distSeg(c, a, b), distSeg(d, a, b)});
}

// Line through a and b as  A*x + B*y + C = 0  (integers stay integers).
// (A, B) is a normal (perpendicular) arrow; A*x+B*y+C has the sign of side(a,b,(x,y)).
void lineEq(P a, P b, T& A, T& B, T& C) {
  A = a.y - b.y;
  B = b.x - a.x;
  C = -(A * a.x + B * a.y);
}

// Perpendicular bisector of ab (all points equally far from a and b), as two points.
void perpBisector(P a, P b, P& p1, P& p2) {
  P m = (a + b) / 2;                             // [LD] midpoint
  p1 = m;
  p2 = m + perp(b - a);
}

// Canonical form of an integer direction, for map/set keys:
//   divide by gcd so (2,4) and (1,2) match.
//   undirected = true: also make (-1,-2) match (1,2) (a LINE has no arrow head).
//   MODIFY: undirected = false when direction matters (rays, "same direction").
pair<ll, ll> dirKey(ll dx, ll dy, bool undirected = true) {
  ll g = gcdll(llabs(dx), llabs(dy));              // gcdll(0,0) = 0 -> caller must avoid (0,0)
  dx /= g; dy /= g;
  if (undirected && (dx < 0 || (dx == 0 && dy < 0))) { dx = -dx; dy = -dy; }
  return {dx, dy};
}
// Perpendicular direction of (dx,dy) is (-dy, dx): dirKey(-dy, dx) finds all lines at 90°.
