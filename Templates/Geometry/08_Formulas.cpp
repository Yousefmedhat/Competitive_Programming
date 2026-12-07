/* =============================================================================
 * 08  FORMULAS & NUMERIC TOOLS                       NEEDS: 00_Base.cpp
 * -----------------------------------------------------------------------------
 * TRIANGLE  (sides a, b, c opposite corners A, B, C; s = (a+b+c)/2)
 *   | quantity        | formula                                        |
 *   |-----------------|------------------------------------------------|
 *   | area            | |cross(B-A, C-A)| / 2   (best with coordinates) |
 *   | area (sides)    | Heron: sqrt(s(s-a)(s-b)(s-c))  (see heron())    |
 *   | area (2 sides)  | a*b*sin(C) / 2                                  |
 *   | law of cosines  | c^2 = a^2 + b^2 - 2ab cos(C)                    |
 *   | law of sines    | a / sin(A) = b / sin(B) = c / sin(C) = 2R        |
 *   | circumradius R  | abc / (4 * area)                                |
 *   | inradius r      | area / s                                        |
 *   | right angle at C| a^2 + b^2 = c^2  <=>  dot(A-C, B-C) = 0 (exact!) |
 *   | triangle exists | a + b > c for all three (strict: no flat triangle)|
 *   | angle type at C | dot(A-C, B-C) > 0 acute, = 0 right, < 0 obtuse  |
 *
 * REGULAR POLYGON with n sides of length a (R = circumradius, r = apothem)
 *   R = a / (2 sin(pi/n)),  r = a / (2 tan(pi/n)),  area = n a^2 / (4 tan(pi/n))
 *   with perimeter P (a = P/n): area = P^2 / (4 n tan(pi/n)).
 *   interior angle = (n-2) * 180 / n degrees.
 *
 * OTHER
 *   circle area pi r^2, circumference 2 pi r.  ellipse area pi a b.
 *   sphere: area 4 pi r^2, volume 4/3 pi r^3.  cone/pyramid: base * h / 3.
 *   spherical cap of height h: volume pi h^2 (3r - h) / 3, area 2 pi r h.
 *   Euler (planar graph): V - E + F = 2 (F counts the outer face). Regions cut
 *   by lines in a plane: 1 + (#lines) + (#intersection points), if no 3 meet at a point.
 *   Pick: Area = I + B/2 - 1 (integer corners; see 02_Polygons).
 *   lattice points on segment (x1,y1)-(x2,y2): gcd(|dx|,|dy|) + 1.
 *   polygon interior angles sum: (n - 2) * 180.
 *   sin/cos of common angles: 30° (1/2, √3/2), 45° (√2/2), 60° (√3/2, 1/2).
 *
 * NUMERIC TOOLS
 *   ternaryMin(f, lo, hi)   minimum of a function that goes down then up (unimodal)
 *   bsReal(ok, lo, hi)      smallest x with ok(x) true, ok monotone false..true
 *   simpson(f, a, b)        integral of f from a to b (adaptive Simpson)
 * EDGE CASES
 *   !! ternary search needs STRICTLY unimodal f: flat parts break it.
 *   !! loop a FIXED number of times (100-200) instead of while(hi-lo > EPS):
 *      with big values hi-lo may never get below EPS -> infinite loop / TLE.
 *   !! Heron is unstable for needle-thin triangles: prefer coordinates, or the
 *      stable form with a >= b >= c: sqrt((a+(b+c))(c-(a-b))(c+(a-b))(a+(b-c)))/4.
 * ============================================================================= */

ld heron(ld a, ld b, ld c) {                 // stable version: sort so a >= b >= c
  if (a < b) swap(a, b);
  if (a < c) swap(a, c);
  if (b < c) swap(b, c);
  return safeSqrt((a + (b + c)) * (c - (a - b)) * (c + (a - b)) * (a + (b - c))) / 4;
}

// minimum of a unimodal f on [lo, hi]. MODIFY: maximum -> compare with >.
ld ternaryMin(function<ld(ld)> f, ld lo, ld hi, int iters = 200) {
  for (int it = 0; it < iters; it++) {
    ld m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
    if (f(m1) < f(m2)) hi = m2; else lo = m1;   // the minimum can't be in the worse third
  }
  return (lo + hi) / 2;                          // the x of the minimum; f(x) is the value
}

// smallest x in [lo, hi] with ok(x) == true (ok is false ... false true ... true)
ld bsReal(function<bool(ld)> ok, ld lo, ld hi, int iters = 200) {
  for (int it = 0; it < iters; it++) {
    ld mid = (lo + hi) / 2;
    if (ok(mid)) hi = mid; else lo = mid;
  }
  return hi;
}

// adaptive Simpson: split until the parabola fit is good enough.
ld simpsonRec(function<ld(ld)>& f, ld a, ld b, ld fa, ld fm, ld fb, ld whole, ld eps, int depth) {
  ld m = (a + b) / 2, lm = (a + m) / 2, rm = (m + b) / 2;
  ld flm = f(lm), frm = f(rm);
  ld left = (m - a) / 6 * (fa + 4 * flm + fm), right = (b - m) / 6 * (fm + 4 * frm + fb);
  if (depth <= 0 || fabsl(left + right - whole) <= 15 * eps)
    return left + right + (left + right - whole) / 15;
  return simpsonRec(f, a, m, fa, flm, fm, left, eps / 2, depth - 1) +
         simpsonRec(f, m, b, fm, frm, fb, right, eps / 2, depth - 1);
}
ld simpson(function<ld(ld)> f, ld a, ld b, ld eps = 1e-10) {
  ld fa = f(a), fm = f((a + b) / 2), fb = f(b);
  return simpsonRec(f, a, b, fa, fm, fb, (b - a) / 6 * (fa + 4 * fm + fb), eps, 50);
}
