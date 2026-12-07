// Brute-force tests for every geometry template.  Build from Templates/Geometry:
//   g++ -std=c++17 -O2 -Wall Tests/geometry_test.cpp -o gt && ./gt
//   exact mode: g++ -std=c++17 -O2 -DEXACT_TEST Tests/geometry_test.cpp -o gte && ./gte
#include <climits>
#include "../00_Base.cpp"
#include "../01_Lines.cpp"
#include "../02_Polygons.cpp"
#include "../03_ConvexHull.cpp"
#include "../04_Angles.cpp"
#include "../05_Circles.cpp"
#include "../06_HalfPlanes.cpp"
#include "../07_3D.cpp"
#include "../08_Formulas.cpp"

mt19937 rng(12345);
ll rnd(ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); }
ld rndd(ld lo, ld hi) { return uniform_real_distribution<double>((double)lo, (double)hi)(rng); }
P rp(ll C) { return P(rnd(-C, C), rnd(-C, C)); }
int fails = 0, checks = 0;
#define CHECK(cond, msg) do { checks++; if (!(cond)) { fails++; static map<int,int> seen; if (seen[__LINE__]++ < 3) cerr << "FAIL " << msg << " line " << __LINE__ << endl; } } while (0)
bool near(ld a, ld b, ld tol = 1e-6) { return fabsl(a - b) <= tol * max((ld)1, (ld)fabsl(b)); }

void testLines() {
  for (int it = 0; it < 20000; it++) {
    ll C = it % 2 ? 3 : 50;
    P a = rp(C), b = rp(C), c = rp(C), d = rp(C), p = rp(C);
    if (a == b || c == d) continue;
    // onSegment: exact rational brute: collinear and within bounding box
    bool onB = cross(b - a, p - a) == 0 && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
    CHECK(onSegment(p, a, b) == onB, "onSegment");
    // segIntersects vs segSegPoints vs distSegSeg
    bool si = segIntersects(a, b, c, d);
    vector<P> pts = segSegPoints(a, b, c, d);
    CHECK(si == !pts.empty(), "segIntersects vs segSegPoints");
    // brute distance with ternary-free sampling: min over endpoints is exact unless they cross
    ld bd = min({distSeg(a, c, d), distSeg(b, c, d), distSeg(c, a, b), distSeg(d, a, b)});
    if (!si) CHECK(bd > 1e-9, "non-intersecting but distance 0");
    for (P q : pts) CHECK(distSeg(q, a, b) < 1e-9 && distSeg(q, c, d) < 1e-9, "segSegPoints point not on both");
    if (pts.size() == 2) CHECK(ccw(a, b, c) == 0 && ccw(a, b, d) == 0, "overlap must be collinear");
    // proper cross <=> one point not an endpoint
    if (segProperCross(a, b, c, d)) CHECK(pts.size() == 1, "proper cross one point");
    // lineLine
    P o; int r = lineLine(a, b, c, d, o);
    if (r == 1) CHECK(distLine(o, a, b) < 1e-7 && distLine(o, c, d) < 1e-7, "lineLine point");
    if (r == -1) CHECK(ccw(a, b, c) == 0 && ccw(a, b, d) == 0, "same line");
    if (r == 0) CHECK(cross(b - a, d - c) == 0 && ccw(a, b, c) != 0, "parallel");
    // project / reflect / distLine
    P h = project(p, a, b);
    CHECK(fabsl((ld)dot(h - p, b - a)) < 1e-7 && distLine(h, a, b) < 1e-7, "project");
    P rf = reflect(p, a, b);
    CHECK(near(distLine(rf, a, b), distLine(p, a, b)) && near(dist(rf, a), dist(p, a)), "reflect");
    CHECK(near(distLine(p, a, b), dist(p, h)), "distLine");
    // distSeg brute: sample t
    ld best = 1e18; for (int k = 0; k <= 2000; k++) { ld t = k / 2000.0L; best = min(best, len(p - (a + (b - a) * t))); }
    CHECK(distSeg(p, a, b) <= best + 1e-9 && distSeg(p, a, b) >= best - 0.05 * C, "distSeg");
    // projectSeg: on the segment, distance matches distSeg, and no sampled point is closer
    P ps = projectSeg(p, a, b);
    CHECK(distSeg(ps, a, b) < 1e-9 && near(dist(p, ps), distSeg(p, a, b)), "projectSeg");
    CHECK(dist(p, ps) <= best + 1e-9, "projectSeg not closest");
    CHECK(projectSeg(p, a, a) == a, "projectSeg degenerate");
    // distRay <= distSeg, and >= distLine
    CHECK(distRay(p, a, b) <= distSeg(p, a, b) + 1e-9 && distRay(p, a, b) >= distLine(p, a, b) - 1e-9, "distRay");
    // intersectParams agree with lineLine
    ld t, s;
    if (intersectParams(a, b - a, c, d - c, t, s)) {
      P q1 = a + (b - a) * t, q2 = c + (d - c) * s;
      CHECK(dist(q1, q2) < 1e-7, "intersectParams");
      bool inside = t > -EPS && t < 1 + EPS && s > -EPS && s < 1 + EPS;
      CHECK(inside == si, "params range vs segIntersects");
    }
    // lineEq
    T A, B, Cc; lineEq(a, b, A, B, Cc);
    CHECK(sgn(A * p.x + B * p.y + Cc) == side(a, b, p), "lineEq sign");
  }
  // dirKey
  CHECK(dirKey(2, 4) == dirKey(-1, -2), "dirKey undirected");
  CHECK(dirKey(2, 4, false) != dirKey(-1, -2, false), "dirKey directed");
  CHECK(dirKey(0, -5) == make_pair(0LL, 1LL), "dirKey vertical");
}

vector<P> randomHullPoly(int n, ll C) { vector<P> v; for (int i = 0; i < n; i++) v.push_back(rp(C)); return convexHull(v); }
// random simple polygon: star-shaped around the origin
vector<P> randomStar(int n, ld R) {
  vector<ld> ang; for (int i = 0; i < n; i++) ang.push_back(rndd(0, 2 * PI));
  sort(ang.begin(), ang.end());
  vector<P> v; for (ld a : ang) { ld r = rndd(R / 4, R); v.push_back(P(r * cosl(a), r * sinl(a))); }
  return v;
}

void testPolygons() {
  // inPolygon vs winding angle sum on star polygons (non-convex)
  for (int it = 0; it < 3000; it++) {
    vector<P> poly = randomStar(rnd(3, 12), 10);
    if (it % 2) reverse(poly.begin(), poly.end());
    P p(rndd(-11, 11), rndd(-11, 11));
    ld w = 0; int n = poly.size();
    for (int i = 0; i < n; i++) w += atan2l(cross(poly[i] - p, poly[(i + 1) % n] - p), dot(poly[i] - p, poly[(i + 1) % n] - p));
    int brute = fabsl(w) > PI ? 1 : -1;
    CHECK(inPolygon(poly, p) == brute, "inPolygon star");
    // area: shoelace vs triangulation from origin (star around origin)
    ld A = 0; for (int i = 0; i < n; i++) A += fabsl(cross(poly[i], poly[(i + 1) % n])) / 2;
    if (inPolygon(poly, P(0, 0)) == 1) CHECK(near(area(poly), A), "area star");
  }
  // integer polygons: boundary, Pick, inConvex
  for (int it = 0; it < 3000; it++) {
    vector<P> h = randomHullPoly(rnd(1, 12), it % 2 ? 4 : 10);
    ll I = 0, Bd = 0;
    for (int x = -12; x <= 12; x++) for (int y = -12; y <= 12; y++) {
      int r1 = inPolygon(h, P(x, y)), r2 = inConvex(h, P(x, y));
      if (h.size() >= 3) CHECK(r1 == r2, "inConvex vs inPolygon");
      if (r1 == 1) I++;
      if (r1 == 0) Bd++;
    }
    if (h.size() >= 3) {
      CHECK(boundaryLattice(h) == Bd, "boundaryLattice");
      CHECK(interiorLattice(h) == I, "Pick interior");
      CHECK(isConvex(h, false), "hull isConvex");
    }
  }
  // inConvex on the hull's vertices and edge midpoints
  for (int it = 0; it < 2000; it++) {
    vector<P> h = randomHullPoly(rnd(3, 15), 100);
    if (h.size() < 3) continue;
    for (int i = 0; i < (int)h.size(); i++) {
      CHECK(inConvex(h, h[i]) == 0, "vertex on boundary");
      P m = (h[i] + h[(i + 1) % h.size()]) / 2;
      CHECK(inConvex(h, m) == 0, "edge midpoint on boundary");
    }
  }
  // centroid
  vector<P> sq = {P(0, 0), P(2, 0), P(2, 2), P(0, 2)};
  CHECK(centroid(sq) == P(1, 1), "centroid square");
  for (int it = 0; it < 500; it++) {
    P a = rp(50), b = rp(50), c = rp(50);
    if (ccw(a, b, c) == 0) continue;
    P g = centroid({a, b, c});
    CHECK(near(g.x, (ld)(a.x + b.x + c.x) / 3) && near(g.y, (ld)(a.y + b.y + c.y) / 3), "centroid triangle");
  }
  // cutPolygon / convexIntersect: area via Monte Carlo-free grid brute on small ints
  for (int it = 0; it < 500; it++) {
    vector<P> A = randomHullPoly(8, 10), B = randomHullPoly(8, 10);
    if (A.size() < 3 || B.size() < 3) continue;
    vector<P> I = convexIntersect(A, B);
    // brute: fine grid count
    ld cell = 0.05, cnt = 0;
    for (ld x = -10 + cell / 2; x < 10; x += cell) for (ld y = -10 + cell / 2; y < 10; y += cell)
      if (inPolygon(A, P(x, y)) >= 0 && inPolygon(B, P(x, y)) >= 0) cnt++;
    ld brute = cnt * cell * cell, got = I.size() >= 3 ? area(I) : 0;
    CHECK(fabsl(brute - got) < 2.5, "convexIntersect area " << brute << " " << got);
  }
}

void testHull() {
  for (int it = 0; it < 4000; it++) {
    int n = rnd(1, 30); ll C = it % 3 == 0 ? 3 : 1000;
    vector<P> v; for (int i = 0; i < n; i++) v.push_back(rp(C));
    if (it % 7 == 0) for (auto& p : v) p = P(p.x, 2 * p.x + 1);   // all collinear
    for (int kc = 0; kc < 2; kc++) {
      vector<P> h = convexHull(v, kc);
      int m = h.size();
      for (P p : v) CHECK(m < 3 ? true : inPolygon(h, p) >= 0, "point outside hull");
      if (m >= 3) {
        for (int i = 0; i < m; i++) {
          int s = ccw(h[i], h[(i + 1) % m], h[(i + 2) % m]);
          CHECK(kc ? s >= 0 : s > 0, "hull turn");
        }
        if (kc) for (P p : v) if (inPolygon(h, p) == 0) CHECK(find(h.begin(), h.end(), p) != h.end(), "collinear kept");
      }
      CHECK(sgn(area2(h)) >= 0, "hull ccw");
    }
    // diameter / closest pair
    vector<P> h = convexHull(v);
    T bd = 0, bc = numeric_limits<T>::max();
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { bd = max(bd, dist2(v[i], v[j])); bc = min(bc, dist2(v[i], v[j])); }
    CHECK(near(diameter2(h), bd), "diameter");
    if (n >= 2) CHECK(near(closestPair2(v), bc), "closest pair " << closestPair2(v) << " " << bc);
    // min width brute: for every pair of hull points as a direction
    if (h.size() >= 3) {
      ld bw = 1e30; int m = h.size();
      for (int i = 0; i < m; i++) { ld mx = 0; for (P p : h) mx = max(mx, distLine(p, h[i], h[(i + 1) % m])); bw = min(bw, mx); }
      CHECK(near(minWidth(h), bw), "minWidth");
    }
  }
  // minkowski
  for (int it = 0; it < 2000; it++) {
    vector<P> A = randomHullPoly(rnd(3, 10), 50), B = randomHullPoly(rnd(3, 10), 50);
    if (A.size() < 3 || B.size() < 3) continue;
    vector<P> all; for (P a : A) for (P b : B) all.push_back(a + b);
    vector<P> M = minkowski(A, B);
    CHECK(convexHull(M) == convexHull(all), "minkowski");
  }
}

void testAngles() {
  for (int it = 0; it < 2000; it++) {
    vector<P> v; int n = rnd(1, 30); ll C = it % 2 ? 2 : 100;
    P c = rp(C);
    for (int i = 0; i < n; i++) { P p = rp(C); if (!(p == c)) v.push_back(p); }
    n = v.size(); if (!n) continue;
    vector<P> s = v; sortAround(s, c);
    for (int i = 0; i + 1 < n; i++) CHECK(angleOf(s[i] - c) <= angleOf(s[i + 1] - c) + 1e-12, "polar order");
    vector<P> q = v;
    vector<int> cnt = halfPlaneCounts(c, q);
    for (int i = 0; i < n; i++) {
      int b = 0; for (P p : q) if (ccw(c, q[i], p) > 0) b++;
      CHECK(cnt[i] == b, "halfPlaneCounts " << cnt[i] << " " << b);
    }
  }
  for (int it = 0; it < 2000; it++) {
    int n = rnd(1, 20); vector<ld> a; for (int i = 0; i < n; i++) a.push_back(rnd(0, 359) * PI / 180);
    ld w = rnd(0, 360) * PI / 180;
    int b = 0;
    for (int i = 0; i < n; i++) { int c = 0; for (int j = 0; j < n; j++) if (normAngle(a[j] - a[i]) <= w + 1e-9 || fabsl(normAngle(a[j] - a[i]) - 2 * PI) < 1e-9) c++; b = max(b, c); }
    CHECK(maxInWindow(a, w) == b, "maxInWindow");
  }
  CHECK(near(angleBetween(P(1, 0), P(-1, 1)), 3 * PI / 4), "angleBetween");
  CHECK(near(ccwAngle(P(0, 1), P(1, 0)), 3 * PI / 2), "ccwAngle");
  CHECK(near(angleAt(P(1, 0), P(0, 0), P(0, 5)), PI / 2), "angleAt");
}

void testCircles() {
  for (int it = 0; it < 20000; it++) {
    ll C = it % 2 ? 4 : 30;
    P c1 = rp(C), c2 = rp(C), a = rp(C), b = rp(C); ld r1 = rnd(1, C), r2 = rnd(1, C);
    if (a == b) continue;
    for (P q : lineCircle(a, b, c1, r1)) CHECK(fabsl(dist(q, c1) - r1) < 1e-7 && distLine(q, a, b) < 1e-7, "lineCircle");
    CHECK((int)lineCircle(a, b, c1, r1).size() == (sgn(distLine(c1, a, b) - r1) > 0 ? 0 : sgn(distLine(c1, a, b) - r1) == 0 ? 1 : 2), "lineCircle count");
    vector<P> cc = circleCircle(c1, r1, c2, r2);
    for (P q : cc) CHECK(fabsl(dist(q, c1) - r1) < 1e-7 && fabsl(dist(q, c2) - r2) < 1e-7, "circleCircle");
    int rel = circleRelation(c1, r1, c2, r2);
    int expect = rel == 2 ? 2 : (rel == 1 || rel == 3) ? 1 : 0;
    CHECK((int)cc.size() == expect, "circleRelation count");
    // tangents from a
    auto ts = tangentsFrom(a, c1, r1);
    for (P t : ts) CHECK(fabsl(dist(t, c1) - r1) < 1e-7 && fabsl(dot(t - c1, a - t)) < 1e-6, "tangentsFrom");
    // common tangents
    for (int sgn2 : {1, -1}) for (auto pr : commonTangents(c1, r1, c2, sgn2 * r2)) {
      P t1 = pr.first, t2 = pr.second;
      if (t1 == t2) continue;
      CHECK(fabsl(distLine(c1, t1, t2) - r1) < 1e-6 && fabsl(distLine(c2, t1, t2) - r2) < 1e-6, "commonTangents");
    }
    // circumcircle / incircle
    P cen; ld r;
    if (circumcircle(a, b, c1, cen, r)) CHECK(near(dist(cen, a), r) && near(dist(cen, b), r) && near(dist(cen, c1), r), "circumcircle");
    if (incircle(a, b, c1, cen, r)) CHECK(near(distLine(cen, a, b), r) && near(distLine(cen, b, c1), r) && near(distLine(cen, c1, a), r) && inPolygon({a, b, c1}, cen) == 1, "incircle");
    for (P q : centersThrough(a, b, r1)) CHECK(near(dist(q, a), r1) && near(dist(q, b), r1), "centersThrough");
    CHECK(inCircle(c1, r1, c1 + P(r1, 0)) == 0, "inCircle on");
  }
  // circleInterArea vs Simpson integration of vertical overlap length
  for (int it = 0; it < 300; it++) {
    P c1(rndd(-5, 5), rndd(-5, 5)), c2(rndd(-5, 5), rndd(-5, 5)); ld r1 = rndd(0.5, 5), r2 = rndd(0.5, 5);
    auto f = [&](ld x) -> ld {
      ld h1 = r1 * r1 - (x - c1.x) * (x - c1.x), h2 = r2 * r2 - (x - c2.x) * (x - c2.x);
      if (h1 <= 0 || h2 <= 0) return 0;
      ld lo = max(c1.y - sqrtl(h1), c2.y - sqrtl(h2)), hi = min(c1.y + sqrtl(h1), c2.y + sqrtl(h2));
      return max((ld)0, hi - lo);
    };
    ld brute = 0; int N = 20000; ld L = -11, R = 11;
    for (int i = 0; i < N; i++) brute += f(L + (i + 0.5) * (R - L) / N) * (R - L) / N;
    CHECK(fabsl(brute - circleInterArea(c1, r1, c2, r2)) < 1e-3, "circleInterArea " << brute << " " << circleInterArea(c1, r1, c2, r2));
  }
  // circlePolyArea vs polygonal circle cut (convex polys) and star polygons via fine N-gon
  for (int it = 0; it < 200; it++) {
    vector<P> poly = randomHullPoly(10, 10);
    if (poly.size() < 3) continue;
    P c(rndd(-6, 6), rndd(-6, 6)); ld r = rndd(0.5, 9);
    vector<P> circ; int N = 4000; for (int i = 0; i < N; i++) circ.push_back(c + P(cosl(2 * PI * i / N), sinl(2 * PI * i / N)) * r);
    vector<P> I = convexIntersect(circ, poly);
    ld brute = I.size() >= 3 ? area(I) : 0;
    CHECK(fabsl(brute - circlePolyArea(c, r, poly)) < 1e-3 * max((ld)1, brute), "circlePolyArea");
    vector<P> rev = poly; reverse(rev.begin(), rev.end());
    CHECK(near(circlePolyArea(c, r, rev), circlePolyArea(c, r, poly)), "circlePolyArea CW");
  }
  // mec vs brute
  for (int it = 0; it < 1500; it++) {
    int n = rnd(1, 12); vector<P> v; for (int i = 0; i < n; i++) v.push_back(rp(it % 2 ? 3 : 100));
    auto res = mec(v);
    for (P p : v) CHECK(dist(p, res.first) <= res.second + 1e-6, "mec contains");
    ld best = 1e30;
    auto tryC = [&](P o, ld r) { for (P p : v) if (dist(p, o) > r + 1e-7) return; best = min(best, r); };
    for (int i = 0; i < n; i++) { tryC(v[i], 0); for (int j = i + 1; j < n; j++) { tryC((v[i] + v[j]) / 2, dist(v[i], v[j]) / 2);
      for (int k = j + 1; k < n; k++) { P o; ld r; if (circumcircle(v[i], v[j], v[k], o, r)) tryC(o, r); } } }
    CHECK(near(res.second, best), "mec radius " << res.second << " " << best);
  }
}

void testHalfPlanes() {
  for (int it = 0; it < 3000; it++) {
    int k = rnd(1, 8);
    vector<HP> hs; vector<P> box = {P(-100, -100), P(100, -100), P(100, 100), P(-100, 100)}, cur = box;
    for (int i = 0; i < k; i++) {
      P a = rp(it % 2 ? 3 : 20), b = rp(it % 2 ? 3 : 20); if (a == b) { i--; continue; }
      hs.push_back(HP(a, b)); cur = cutPolygon(cur, a, b);
    }
    addBox(hs, 100);
    vector<P> got = hpIntersect(hs);
    ld A1 = cur.size() >= 3 ? area(cur) : 0, A2 = got.size() >= 3 ? area(got) : 0;
    CHECK(fabsl(A1 - A2) < 1e-6, "hpIntersect area " << A1 << " " << A2);
    if (got.size() >= 3) CHECK(sgn(area2(got)) > 0, "hp ccw");
  }
}

void test3D() {
  for (int it = 0; it < 3000; it++) {
    auto r3 = [&]() { return P3(rnd(-20, 20), rnd(-20, 20), rnd(-20, 20)); };
    P3 a = r3(), b = r3(), c = r3(), d = r3(), p = r3();
    P3 n; ld dd;
    if (planeFrom(a, b, c, n, dd)) {
      CHECK(fabsl(distPlane(a, n, dd)) < 1e-9 && fabsl(distPlane(c, n, dd)) < 1e-9, "plane");
      P3 q = projPlane(p, n, dd);
      CHECK(fabsl(distPlane(q, n, dd)) < 1e-9 && near(len3(p - q), fabsl(distPlane(p, n, dd))), "projPlane");
      P3 o; if (linePlane(p, d, n, dd, o)) CHECK(fabsl(distPlane(o, n, dd)) < 1e-6 && distLine3(o, p, d) < 1e-6, "linePlane");
      CHECK(near(tetraVolume(a, b, c, p), triArea3(a, b, c) * fabsl(distPlane(p, n, dd)) / 3), "tetraVolume");
    }
    if (norm2_3(b - a) > 0 && norm2_3(d - c) > 0) {
      ld best = 1e30;  // brute: nested ternary on parameters
      auto g = [&](ld t) { return distLine3(a + (b - a) * t, c, d); };
      ld lo = -1e3, hi = 1e3; for (int k = 0; k < 300; k++) { ld m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3; if (g(m1) < g(m2)) hi = m2; else lo = m1; }
      best = g(lo);
      CHECK(fabsl(distLines3(a, b, c, d) - best) < 1e-5, "distLines3");
    }
    if (norm2_3(a) > 0) {
      ld t = rndd(-7, 7); P3 q = rotAxis(p, a, t);
      CHECK(near(len3(q), len3(p)) && near(dot3(q, unit3(a)), dot3(p, unit3(a))), "rotAxis");
    }
  }
  P3 q = rotAxis(P3(1, 0, 0), P3(0, 0, 1), PI / 2);
  CHECK(fabsl(q.x) < 1e-12 && near(q.y, 1), "rotAxis CCW looking down");
  CHECK(near(greatCircle(1, 0, 0, 0, PI / 2), PI / 2), "greatCircle");
}

void testFormulas() {
  for (int it = 0; it < 2000; it++) {
    P a = rp(100), b = rp(100), c = rp(100);
    CHECK(fabsl(heron(dist(a, b), dist(b, c), dist(c, a)) - area({a, b, c})) < 1e-6, "heron");
  }
  CHECK(near(ternaryMin([](ld x) { return (x - 3) * (x - 3); }, -100, 100), 3), "ternary");
  CHECK(near(bsReal([](ld x) { return x * x >= 2; }, 0, 2), sqrtl(2)), "bsReal");
  CHECK(near(simpson([](ld x) { return sinl(x); }, 0, PI), 2), "simpson");
  // prodCmp vs __int128 on random and extreme values
  for (int it = 0; it < 200000; it++) {
    ll v[4];
    for (ll& x : v) { int k = rnd(0, 3); x = k == 0 ? rnd(-5, 5) : k == 1 ? rnd(LLONG_MIN, LLONG_MAX) : k == 2 ? (rnd(0, 1) ? LLONG_MAX : LLONG_MIN) : rnd(-3000000000LL, 3000000000LL); }
#ifdef __SIZEOF_INT128__
    lll r = (lll)v[0] * v[1] - (lll)v[2] * v[3];
    CHECK(prodCmp(v[0], v[1], v[2], v[3]) == (r > 0) - (r < 0), "prodCmp");
#endif
  }
  stringstream ss; auto old = cout.rdbuf(ss.rdbuf()); printLd(-1e-12, 6); cout.rdbuf(old);
  CHECK(ss.str() == "0.000000", "printLd -0");
}

#ifdef EXACT_TEST
// ll mode: only [EXACT] functions, with coordinates up to 1e9 (cross ~ 8e18, still fits ll)
void testExact() {
  ll C = 1000000000;
  for (int it = 0; it < 20000; it++) {
    P a = rp(C), b = rp(C), c = rp(C);
    // a point exactly on segment ab: a + k*(b-a)/g with integer steps
    P v = b - a; ll g = gcdll(llabs(v.x), llabs(v.y)); if (g == 0) continue;
    P step = P(v.x / g, v.y / g); ll k = rnd(0, g);
    P on = a + step * k, off = on + perp(step);
    if (llabs(off.x) > C || llabs(off.y) > C) continue;   // keep every input inside the bound
    CHECK(onSegment(on, a, b), "exact onSegment");
    CHECK(!onSegment(off, a, b), "exact off segment");
    P bey = a - step;
    if (llabs(bey.x) <= C && llabs(bey.y) <= C) CHECK(!onSegment(bey, a, b), "exact beyond end");
    CHECK(crossSign128(v.x, v.y, c.x - a.x, c.y - a.y) == ccw(a, b, c), "cross128 sign");
    // touching T shape: segment from `on` going sideways touches ab
    CHECK(segIntersects(a, b, on, off), "exact T touch");
    CHECK(!segProperCross(a, b, on, off), "T touch is not proper");
    T A, B, Cc; lineEq(a, b, A, B, Cc);
    CHECK(A * on.x + B * on.y + Cc == 0, "exact lineEq");
  }
  // hull / Pick / polygons with small coords in exact mode
  for (int it = 0; it < 2000; it++) {
    vector<P> v; for (int i = 0; i < 12; i++) v.push_back(rp(it % 2 ? 1000000000 : 8));
    vector<P> h = convexHull(v);
    for (P p : v) CHECK(h.size() < 3 || inPolygon(h, p) >= 0, "exact hull contains");
    for (P p : v) if (h.size() >= 3) CHECK(inConvex(h, p) == inPolygon(h, p), "exact inConvex");
    if (h.size() >= 3 && it % 2 == 0) {
      ll I = 0; for (int x = -8; x <= 8; x++) for (int y = -8; y <= 8; y++) I += inPolygon(h, P(x, y)) == 1;
      CHECK(interiorLattice(h) == I, "exact Pick");
    }
    T bd = 0; for (P p : v) for (P q : v) bd = max(bd, dist2(p, q));
    if (it % 2 == 0) CHECK(diameter2(h) == bd, "exact diameter");
    P c = rp(it % 2 ? 1000000000 : 8); vector<P> w; for (P p : v) if (!(p == c)) w.push_back(p);
    vector<int> cnt = halfPlaneCounts(c, w);
    for (int i = 0; i < (int)w.size(); i++) { int b = 0; for (P p : w) b += ccw(c, w[i], p) > 0; CHECK(cnt[i] == b, "exact halfPlaneCounts"); }
  }
}
#endif

int main() {
#ifdef EXACT_TEST
  testExact();
#else
  testLines(); testPolygons(); testHull(); testAngles(); testCircles(); testHalfPlanes(); test3D(); testFormulas();
#endif
  cout << checks << " checks, " << fails << " failures" << endl;
  return fails != 0;
}
