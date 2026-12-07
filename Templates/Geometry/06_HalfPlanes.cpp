/* =============================================================================
 * 06  HALF-PLANE INTERSECTION                NEEDS: 00_Base.cpp, 01_Lines.cpp
 * -----------------------------------------------------------------------------
 * IN PLAIN WORDS
 *   A half-plane = everything on the LEFT of a directed line (point p, arrow d).
 *   The intersection of many half-planes is one convex polygon (or empty).
 *   Algorithm (O(n log n)):
 *     1) sort the lines by the direction of d (polar sort; parallel lines: keep
 *        only the most restrictive one = the one most to the left).
 *     2) sweep with a deque of lines. Before adding a new line, pop lines from
 *        the BACK while the last corner is outside the new half-plane; same at
 *        the FRONT (the polygon is a ring, the new line can cut both ends).
 *     3) at the end clean the back against the front once more.
 *     4) corners = intersections of neighbouring lines in the deque.
 *
 * HOW TO USE
 *   vector<HP> hs;
 *   hs.push_back(HP(a, b));              // keep LEFT of the directed line a -> b
 *   addBox(hs, 1e9);                     // MODIFY: bounding box, see edge cases
 *   vector<P> poly = hpIntersect(hs);    // CCW polygon, empty if no area
 *   ld A = area(poly);                   // needs 02_Polygons.cpp
 *
 * EDGE CASES
 *   !! unbounded result (e.g. only 2 half-planes) -> the algorithm is wrong
 *      without a big bounding box. ALWAYS add one (bigger than any coordinate).
 *   !! a result with zero area (just a segment or a point) returns EMPTY here.
 *      MODIFY (touching counts as non-empty): push every line outward a hair
 *      first:  h.p = h.p - unit(perp(h.d)) * 1e-7;  then test for a polygon.
 *   !! "right side" constraint -> swap a and b.
 *   !! ax + by + c <= 0 form: points p with A*x+B*y+C <= 0 are LEFT of the
 *      directed line with direction (B, -A) through any point of the line.
 * ============================================================================= */

struct HP {
  P p, d;                                   // the line p + t*d; keep the LEFT side
  ld ang;                                   // direction angle, used only for sorting/ties
  HP() {}
  HP(P a, P b) : p(a), d(b - a), ang(atan2l((ld)(b - a).y, (ld)(b - a).x)) {}
  bool out(P q) const { return sgn(cross(d, q - p)) < 0; }   // q strictly on the RIGHT?
};
P hpInter(const HP& s, const HP& t) {       // intersection point of two (non-parallel) lines
  ld k = (ld)cross(t.p - s.p, t.d) / cross(s.d, t.d);
  return s.p + s.d * k;
}
void addBox(vector<HP>& hs, ld B) {         // square [-B, B]^2, CCW so the inside is LEFT
  P a(-B, -B), b(B, -B), c(B, B), d(-B, B);
  hs.push_back(HP(a, b)); hs.push_back(HP(b, c));
  hs.push_back(HP(c, d)); hs.push_back(HP(d, a));
}

vector<P> hpIntersect(vector<HP> hs) {
  sort(hs.begin(), hs.end(), [](const HP& a, const HP& b) { return a.ang < b.ang; });
  deque<HP> dq;
  for (auto& h : hs) {
    // the newest corner (back) or the oldest corner (front) outside h -> that line is useless
    while (dq.size() > 1 && h.out(hpInter(dq[dq.size() - 1], dq[dq.size() - 2]))) dq.pop_back();
    while (dq.size() > 1 && h.out(hpInter(dq[0], dq[1]))) dq.pop_front();
    if (!dq.empty() && sgn(cross(h.d, dq.back().d)) == 0) {   // parallel to the last line
      if (sgn(dot(h.d, dq.back().d)) < 0) return {};          // opposite arrows: empty strip
      if (h.out(dq.back().p)) dq.pop_back();                  // h is stricter: replace
      else continue;                                          // h is looser: ignore it
    }
    dq.push_back(h);
  }
  // final clean-up: the ends of the ring must also respect each other
  while (dq.size() > 2 && dq[0].out(hpInter(dq[dq.size() - 1], dq[dq.size() - 2]))) dq.pop_back();
  while (dq.size() > 2 && dq.back().out(hpInter(dq[0], dq[1]))) dq.pop_front();
  if (dq.size() < 3) return {};
  vector<P> res;
  for (int i = 0; i < (int)dq.size(); i++) {
    P q = hpInter(dq[i], dq[(i + 1) % dq.size()]);
    if (res.empty() || !(res.back() == q)) res.push_back(q);   // 3 lines through one corner
  }
  while (res.size() > 1 && res.back() == res[0]) res.pop_back();
  if (res.size() < 3) return {};                               // zero area
  return res;
}
