/* =============================================================================
 * 07  3D BASICS                          NEEDS: 00_Base.cpp (for ld, EPS, sgn, PI)
 * -----------------------------------------------------------------------------
 * IN PLAIN WORDS
 *   Same ideas as 2D with one more coordinate.
 *   dot(a, b)   = |a||b|cos(angle)   (same meaning as 2D)
 *   cross(a, b) = an ARROW (not a number) perpendicular to both a and b,
 *                 length = |a||b|sin(angle) = parallelogram area,
 *                 direction by the right-hand rule (fingers a -> b, thumb = cross).
 *   A plane = a normal arrow n + a number d:  all points p with dot(n, p) = d.
 *   triple(a, b, c) = dot(a, cross(b, c)) = signed volume of the box a, b, c
 *                 (= 6 * volume of the tetrahedron). 0 -> the 4 points are coplanar.
 *
 * FUNCTIONS
 *   P3 ops, dot3, cross3, norm2_3, len3, unit3, triple            [EXACT except len/unit]
 *   planeFrom(a,b,c,n,d)    plane through 3 points (false if collinear)
 *   distPlane(p, n, d)      SIGNED distance (+ on the side n points to)
 *   projPlane(p, n, d)      closest point of the plane to p
 *   linePlane(a,b,n,d,out)  where the LINE ab hits the plane (false if parallel)
 *   distLine3(p, a, b)      distance from p to the line ab
 *   distLines3(a,b,c,d)     distance between two (possibly skew) lines
 *   rotAxis(p, axis, t)     rotate p by angle t around an axis through the origin
 *   angle3(a, b)            angle between arrows, [0, pi]
 *   triArea3(a,b,c), tetraVolume(a,b,c,d)
 *   sphereToXYZ(r, lat, lon), greatCircle(r, lat1, lon1, lat2, lon2)
 *
 * EDGE CASES
 *   !! cross3 of parallel arrows = (0,0,0): normalising it divides by zero.
 *   !! rotation direction: rotAxis turns CCW when you look DOWN the axis arrow
 *      (from its tip towards the origin). Flip the axis or use -t for the other way.
 *   !! "rotate the object so that X points along Y": the axis is cross(X, Y),
 *      the angle is angle3(X, Y) (if X, Y parallel pick any perpendicular axis).
 *   !! not included: 3D convex hull (rare at ACPC level).
 * ============================================================================= */

struct P3 {
  ld x, y, z;
  P3(ld x = 0, ld y = 0, ld z = 0) : x(x), y(y), z(z) {}
  P3 operator+(P3 o) const { return P3(x + o.x, y + o.y, z + o.z); }
  P3 operator-(P3 o) const { return P3(x - o.x, y - o.y, z - o.z); }
  P3 operator*(ld k) const { return P3(x * k, y * k, z * k); }
  P3 operator/(ld k) const { return P3(x / k, y / k, z / k); }
};
ld dot3(P3 a, P3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
P3 cross3(P3 a, P3 b) {                     // each coordinate = a 2D cross of the other two
  return P3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
ld norm2_3(P3 a) { return dot3(a, a); }
ld len3(P3 a) { return sqrtl(norm2_3(a)); }
P3 unit3(P3 a) { return a / len3(a); }
ld triple(P3 a, P3 b, P3 c) { return dot3(a, cross3(b, c)); }

// plane through a, b, c as dot(n, p) = d.  n = cross of two edges (not unit length).
bool planeFrom(P3 a, P3 b, P3 c, P3& n, ld& d) {
  n = cross3(b - a, c - a);
  if (sgn(norm2_3(n)) == 0) return false;   // a, b, c on one line: no unique plane
  d = dot3(n, a);
  return true;
}
ld distPlane(P3 p, P3 n, ld d) { return (dot3(n, p) - d) / len3(n); }   // signed
P3 projPlane(P3 p, P3 n, ld d) { return p - n * ((dot3(n, p) - d) / norm2_3(n)); }
// line a + t (b - a) hits dot(n, p) = d at t = (d - n.a) / (n.(b-a))
bool linePlane(P3 a, P3 b, P3 n, ld d, P3& out) {
  ld den = dot3(n, b - a);
  if (sgn(den) == 0) return false;          // parallel (inside the plane or never touching)
  out = a + (b - a) * ((d - dot3(n, a)) / den);
  return true;                              // MODIFY: segment -> also need 0 <= t <= 1
}
ld distLine3(P3 p, P3 a, P3 b) { return len3(cross3(b - a, p - a)) / len3(b - a); }
// skew lines: project the gap (c - a) on the common perpendicular n = cross(v, w)
ld distLines3(P3 a, P3 b, P3 c, P3 d) {
  P3 v = b - a, w = d - c, n = cross3(v, w);
  if (sgn(norm2_3(n)) == 0) return distLine3(c, a, b);   // parallel lines
  return fabsl(dot3(c - a, n)) / len3(n);
}
// Rodrigues: split p into the part along the axis (stays) and the part around it (turns).
P3 rotAxis(P3 p, P3 axis, ld t) {
  P3 k = unit3(axis);
  return p * cosl(t) + cross3(k, p) * sinl(t) + k * (dot3(k, p) * (1 - cosl(t)));
}
ld angle3(P3 a, P3 b) { return atan2l(len3(cross3(a, b)), dot3(a, b)); }
ld triArea3(P3 a, P3 b, P3 c) { return len3(cross3(b - a, c - a)) / 2; }
ld tetraVolume(P3 a, P3 b, P3 c, P3 d) { return fabsl(triple(b - a, c - a, d - a)) / 6; }

// latitude/longitude in RADIANS (lat from the equator, lon around the z axis)
P3 sphereToXYZ(ld r, ld lat, ld lon) {
  return P3(r * cosl(lat) * cosl(lon), r * cosl(lat) * sinl(lon), r * sinl(lat));
}
// shortest path along the sphere surface = r * (angle between the two position arrows)
ld greatCircle(ld r, ld lat1, ld lon1, ld lat2, ld lon2) {
  return r * angle3(sphereToXYZ(1, lat1, lon1), sphereToXYZ(1, lat2, lon2));
}
