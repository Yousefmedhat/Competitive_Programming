/* =============================================================================
 * 05  CIRCLES                         NEEDS: 00_Base.cpp, 01_Lines.cpp above it
 * -----------------------------------------------------------------------------
 * IN PLAIN WORDS
 *   A circle = centre c + radius r. Point p is inside / on / outside by
 *   comparing dist2(p, c) with r*r (squares: exact on integers, no sqrt).
 *   Most circle questions reduce to ONE right triangle: centre, foot of a
 *   perpendicular, and a point on the circle -> Pythagoras.
 *
 * FORMULAS (theta = central angle in RADIANS)
 *   | thing                         | formula                    |
 *   |-------------------------------|----------------------------|
 *   | arc length                    | r * theta                  |
 *   | chord length                  | 2 r sin(theta / 2)         |
 *   | sector area (pizza slice)     | r^2 * theta / 2            |
 *   | segment area (slice - triangle)| r^2 / 2 * (theta - sin theta) |
 *   | tangent length from p (|pc|=d)| sqrt(d^2 - r^2)            |
 *   | angle at c, tangent points    | acos(r / d) on each side   |
 *
 * FUNCTIONS
 *   inCircle(c, r, p)           1 inside, 0 on, -1 outside               [EXACT]
 *   lineCircle(a, b, c, r)      0/1/2 points of LINE ab on the circle    [LD]
 *   circleCircle(c1,r1,c2,r2)   0/1/2 intersection points                [LD]
 *   circleRelation(..)          which of the 6 cases (table below)       [LD]
 *   tangentsFrom(p, c, r)       touching points of tangents from p       [LD]
 *   commonTangents(c1,r1,c2,r2) outer (and inner via -r2) tangent lines  [LD]
 *   circumcircle(a,b,c)         circle through 3 points                  [LD]
 *   incircle(a,b,c)             circle touching 3 sides of a triangle    [LD]
 *   centersThrough(a,b,r)       centres of radius-r circles through a, b [LD]
 *   circleInterArea(..)         area of the overlap of two circles       [LD]
 *   circlePolyArea(c,r,poly)    area of circle ∩ polygon (any simple)    [LD]
 *   mec(pts)                    minimum enclosing circle, expected O(n)  [LD]
 *
 * EDGE CASES
 *   !! same centre (d = 0): circleCircle -> none (or infinitely many if r1 == r2).
 *   !! tangent = touching = exactly 1 point: the EPS case. Decide if it counts.
 *   !! sqrt(negative tiny) / acos(1.0000001) -> NaN: always safeSqrt/safeAcos.
 *   !! circumcircle of 3 COLLINEAR points does not exist (division by 0).
 *   !! p inside the circle -> no tangents. p on the circle -> 1 (p itself).
 *   !! radians vs degrees. sin/cos/acos all use radians.
 * ============================================================================= */

int inCircle(P c, T r, P p) { return -sgn(dist2(p, c) - r * r); }   // compare squares

// LINE through a,b with circle (c, r).  MODIFY for a SEGMENT: keep only points with
// t in [0,1] where t = dot(x - a, b - a) / norm2(b - a)  (or use onSegment).
vector<P> lineCircle(P a, P b, P c, ld r) {
  P h = project(c, a, b);                    // foot of perpendicular from c
  ld d2 = dist2(c, h);                       // squared distance centre -> line
  int s = sgn(d2 - r * r);
  if (s > 0) return {};                      // line misses the circle
  P u = unit(b - a);
  if (s == 0) return {h};                    // tangent: one point
  ld half = safeSqrt(r * r - d2);            // Pythagoras: half of the chord
  return {h - u * half, h + u * half};       // ordered along a->b
}

// Two circles. a = distance from c1 to the chord's midpoint M:
//   a = (d^2 + r1^2 - r2^2) / (2d)  (from r1^2 - a^2 = r2^2 - (d - a)^2),  h = sqrt(r1^2 - a^2).
vector<P> circleCircle(P c1, ld r1, P c2, ld r2) {
  P v = c2 - c1;
  ld d = len(v);
  if (sgn(d) == 0) return {};                // same centre: 0 or infinitely many points
  if (sgn(d - (r1 + r2)) > 0 || sgn(d - fabsl(r1 - r2)) < 0) return {};  // apart / nested
  ld a = (d * d + r1 * r1 - r2 * r2) / (2 * d);
  ld h = safeSqrt(r1 * r1 - a * a);
  P u = v / d, M = c1 + u * a;
  if (sgn(h) == 0) return {M};               // touching
  return {M + perp(u) * h, M - perp(u) * h};
}

// The 6 cases, d = distance of centres (assume r1 >= r2 for the names):
//   | code | case                    | condition         | common points |
//   |  4   | apart                   | d > r1 + r2       | 0             |
//   |  3   | touch outside           | d = r1 + r2       | 1             |
//   |  2   | cross                   | r1-r2 < d < r1+r2 | 2             |
//   |  1   | touch inside            | d = r1 - r2 > 0   | 1             |
//   |  0   | one inside the other    | d < r1 - r2       | 0             |
//   | -1   | identical               | d = 0, r1 = r2    | infinite      |
int circleRelation(P c1, ld r1, P c2, ld r2) {
  ld d = dist(c1, c2);
  if (sgn(d) == 0 && sgn(r1 - r2) == 0) return -1;
  int a = sgn(d - (r1 + r2)), b = sgn(d - fabsl(r1 - r2));
  if (a > 0) return 4;
  if (a == 0) return 3;
  if (b > 0) return 2;
  if (b == 0) return 1;
  return 0;
}

// Tangent points on circle (c, r) of the tangent lines from p.
// In the right triangle (c, p, touch point) the angle at c is acos(r / d).
vector<P> tangentsFrom(P p, P c, ld r) {
  P v = p - c;
  ld d = len(v);
  int s = sgn(d - r);
  if (s < 0) return {};                      // p inside: no tangents
  if (s == 0) return {p};                    // p on the circle: tangent at p itself
  ld al = safeAcos(r / d);
  P u = v / d;
  return {c + rot(u, al) * r, c + rot(u, -al) * r};
}

// Common tangent lines of two circles, as pairs (touch point on circle 1, on circle 2).
// Outer tangents: call with r2.   Inner (crossing between the circles): call with -r2.
// Returns 0, 1 (circles touch) or 2 lines. Same centre -> none.
vector<pair<P, P>> commonTangents(P c1, ld r1, P c2, ld r2) {
  P d = c2 - c1;
  ld dr = r1 - r2, d2 = norm2(d), h2 = d2 - dr * dr;
  if (sgn(d2) == 0 || sgn(h2) < 0) return {};
  h2 = max((ld)0, h2);
  vector<pair<P, P>> res;
  for (int s : {-1, 1}) {
    P v = (d * dr + perp(d) * (sqrtl(h2) * s)) / d2;      // unit normal of the tangent line
    res.push_back({c1 + v * r1, c2 + v * r2});
  }
  if (sgn(h2) == 0) res.pop_back();          // the two lines coincide
  return res;
}

// Circle through 3 points. Centre = intersection of two perpendicular bisectors,
// solved in closed form relative to a.  Returns false if a, b, c are collinear.
bool circumcircle(P a, P b, P c, P& center, ld& r) {
  P u = b - a, v = c - a;
  ld D = 2 * (ld)cross(u, v);
  if (sgn(D) == 0) return false;             // collinear: no circle
  ld nu = norm2(u), nv = norm2(v);
  center = a + P((v.y * nu - u.y * nv) / D, (u.x * nv - v.x * nu) / D);
  r = dist(center, a);
  return true;
}

// Incircle: centre = corners weighted by the length of the OPPOSITE side; r = area / s.
bool incircle(P a, P b, P c, P& center, ld& r) {
  ld la = dist(b, c), lb = dist(c, a), lc = dist(a, b), per = la + lb + lc;
  ld ar = fabsl((ld)orient(a, b, c)) / 2;
  if (sgn(ar) == 0) return false;
  center = (a * la + b * lb + c * lc) / per;
  r = ar / (per / 2);
  return true;
}

// Centres of circles with radius r passing through a and b: on the perpendicular
// bisector, at height sqrt(r^2 - (|ab|/2)^2) from the midpoint. 0, 1 or 2 centres.
vector<P> centersThrough(P a, P b, ld r) {
  P m = (a + b) / 2;
  ld h2 = r * r - dist2(a, b) / 4;
  if (sgn(dist2(a, b)) == 0 || sgn(h2) < 0) return {};
  P u = unit(perp(b - a));
  if (sgn(h2) == 0) return {m};
  ld h = sqrtl(h2);
  return {m + u * h, m - u * h};
}

// Area of the intersection (lens) of two circles = two circular segments.
ld circleInterArea(P c1, ld r1, P c2, ld r2) {
  ld d = dist(c1, c2);
  if (sgn(d - (r1 + r2)) >= 0) return 0;                       // apart / touching
  if (sgn(d - fabsl(r1 - r2)) <= 0) { ld m = min(r1, r2); return PI * m * m; }  // nested
  ld a1 = 2 * safeAcos((d * d + r1 * r1 - r2 * r2) / (2 * d * r1));  // central angle in circle 1
  ld a2 = 2 * safeAcos((d * d + r2 * r2 - r1 * r1) / (2 * d * r2));
  return r1 * r1 / 2 * (a1 - sinl(a1)) + r2 * r2 / 2 * (a2 - sinl(a2));  // two segments
}
// Area of circle 1 minus circle 2 (a "crescent") = PI r1^2 - circleInterArea(...).

// Area of (circle c, r) ∩ (simple polygon). Signed sum over edges of
// area(circle ∩ triangle(c, p[i], p[i+1])); works for CW too (take abs).
// Per triangle: parts inside the circle count as triangle area, parts outside as a sector.
ld circlePolyArea(P c, ld r, const vector<P>& poly) {
  auto tri = [&](P p, P q) -> ld {           // signed area of circle(0,r) ∩ triangle(0,p,q)
    P d = q - p;
    ld a = (ld)dot(d, p) / norm2(d), b = ((ld)norm2(p) - r * r) / norm2(d);
    ld det = a * a - b;                      // where does the line p->q hit the circle?
    auto sector = [&](P u, P v) { return r * r * atan2l((ld)cross(u, v), (ld)dot(u, v)) / 2; };
    if (det <= 0) return sector(p, q);       // segment never enters the circle
    ld sq = sqrtl(det), s = max((ld)0, -a - sq), t = min((ld)1, -a + sq);
    if (t < 0 || 1 <= s) return sector(p, q);
    P u = p + d * s, w = p + d * t;          // the part of the segment inside the circle
    return sector(p, u) + (ld)cross(u, w) / 2 + sector(w, q);
  };
  ld sum = 0;
  int n = poly.size();
  for (int i = 0; i < n; i++) {
    P p = poly[i] - c, q = poly[(i + 1) % n] - c;
    if (sgn(norm2(q - p)) == 0) continue;    // repeated vertex
    sum += tri(p, q);
  }
  return fabsl(sum);
}

// Minimum enclosing circle (Welzl, iterative). Shuffle first -> expected O(n).
// Idea: if point i is outside the current circle, it MUST be on the boundary of the
// new one; restart with i fixed, then with i and j fixed (3 nested loops).
pair<P, ld> mec(vector<P> pts) {
  shuffle(pts.begin(), pts.end(), mt19937(chrono::steady_clock::now().time_since_epoch().count()));
  P o = pts[0];
  ld r = 0;
  auto outside = [&](P p) { return dist(o, p) > r * (1 + 1e-12) + EPS; };  // MODIFY tolerance
  for (int i = 0; i < (int)pts.size(); i++) if (outside(pts[i])) {
    o = pts[i]; r = 0;                                   // circle of just point i
    for (int j = 0; j < i; j++) if (outside(pts[j])) {
      o = (pts[i] + pts[j]) / 2; r = dist(o, pts[i]);    // diameter i-j
      for (int k = 0; k < j; k++) if (outside(pts[k])) {
        ld rr;
        if (!circumcircle(pts[i], pts[j], pts[k], o, rr)) continue;  // collinear: skip
        r = rr;
      }
    }
  }
  return {o, r};
}
