# Geometry Templates — read on site, adapt, paste

Built for ACPC 2026. Every file explains **what it does in plain words**, every
function line by line, marks every **`!!` edge case** and every **`MODIFY`** point.
You are not expected to memorise the insides: read the header, find the function,
check its edge cases against the statement, paste.

**How to paste:** `00_Base.cpp` first (it has all the `#include`s and the point
struct), then the files you need in number order (each header says `NEEDS:`).
No `main()` inside the files. No `bits/stdc++.h`.

**Compiler:** builds with C++11 or newer (tested with clang++ `-std=c++11/14/17`). `gcd` is the template's own
`gcdll`, because `std::gcd` needs `-std=c++17`, and VS Code Code Runner on a Mac compiles as C++14 by default.
**Submit with a 64-bit compiler** (e.g. Codeforces "GNU G++20 64 bit"): 32-bit ones have no `__int128`.
To get C++17 anyway, add `-std=c++17` to Code Runner's `code-runner.executorMap` → `cpp`.

```bash
# run all brute-force tests (2.4 million checks, ~20 s)
g++ -std=c++17 -O2 -Wall Tests/geometry_test.cpp -o gt && ./gt
```

---

## 1. Symptom → function

| The statement says… | Reach for | File |
|---|---|---|
| "left / right turn", "clockwise", "which side" | `orient`, `ccw`, `side` | 00, 01 |
| "do the segments intersect / touch" | `segIntersects` (touch counts), `segProperCross` (strict) | 01 |
| "intersection point of two lines / segments" | `lineLine`, `segSegPoints`, `intersectParams` | 01 |
| ray hits segment, line hits segment | `intersectParams` + the t/s range table | 01 |
| "distance from point to line / segment" | `distLine`, `distSeg`, `distRay` | 01 |
| "mirror", "bounce", "reflection" | `reflect` | 01 |
| "foot of perpendicular", "closest point on a line" | `project` | 01 |
| "closest point on a segment / ray" | `projectSeg` (ray: MODIFY inside) | 01 |
| count parallel / perpendicular / collinear things (integers) | `dirKey` in a map | 01 |
| "area of polygon" | `area2` (exact ×2), `area` | 02 |
| "is the point inside the polygon" | `inPolygon` (any), `inConvex` (convex, O(log n)) | 02 |
| "integer points inside / on the border" | `interiorLattice` (Pick), `boundaryLattice` | 02 |
| "cut the polygon with a line" | `cutPolygon` | 02 |
| intersection of two convex polygons | `convexIntersect` | 02 |
| "centre of mass" | `centroid` | 02 |
| "smallest fence / rubber band", "convex polygon from points" | `convexHull` | 03 |
| "farthest pair" | `convexHull` + `diameter2` | 03 |
| "narrowest strip / slot" | `convexHull` + `minWidth` | 03 |
| "closest pair" | `closestPair2` | 03 |
| "sum of two shapes", "can shape A slide into B" | `minkowski` | 03 |
| "sort by angle", "rotate a line around a point", visibility | `polarLess`, `sortAround` | 04 |
| "how many points on one side of a line through P" (for all lines) | `halfPlaneCounts` | 04 |
| "most points inside an angle / arc of size w" | `maxInWindow` | 04 |
| circle meets a line / another circle | `lineCircle`, `circleCircle`, `circleRelation` | 05 |
| tangent lines | `tangentsFrom`, `commonTangents` | 05 |
| circle through 3 points / inside a triangle | `circumcircle`, `incircle` | 05 |
| circle of radius r through 2 points | `centersThrough` | 05 |
| overlap area of 2 circles, "crescent" | `circleInterArea` | 05 |
| area of circle ∩ polygon | `circlePolyArea` | 05 |
| "smallest circle containing all points" | `mec` | 05 |
| "region satisfying many linear constraints", "kernel of a polygon" | `hpIntersect` | 06 |
| 3D: plane, distance, line-plane, rotation, volume | `07_3D.cpp` | 07 |
| triangle / regular polygon / sphere formulas | header of `08_Formulas.cpp` | 08 |
| "minimise f(x)" where f goes down then up | `ternaryMin` | 08 |
| "smallest x such that …" with real x | `bsReal` | 08 |
| weird curved area | `simpson` (integrate a slice length) | 08 |

---

## 2. Files

| File | Gives you |
|---|---|
| `00_Base.cpp` | `P`, `dot`, `cross`, `orient`, `ccw`, `len`, `dist2`, `perp`, `unit`, `rot`, `rotAround`, angles (`angleOf`, `angleBetween`, `ccwAngle`, `angleAt`, `toRad`), `safeSqrt/Acos/Asin`, `printLd` (no −0), `__int128` sign |
| `01_Lines.cpp` | side, onSegment, segment tests, intersections, projection, reflection, distances, `ax+by+c`, perpendicular bisector, `dirKey` |
| `02_Polygons.cpp` | area, CCW fix, perimeter, point in polygon (general + convex), convexity, centroid, Pick, polygon cut, convex ∩ convex |
| `03_ConvexHull.cpp` | monotone chain hull (with/without collinear), diameter, min width, closest pair, Minkowski sum |
| `04_Angles.cpp` | exact polar sort, sort around a point, circular windows, half-plane counts by sweeping |
| `05_Circles.cpp` | point/line/circle relations, intersections, tangents, circumcircle, incircle, areas, min enclosing circle |
| `06_HalfPlanes.cpp` | half-plane intersection O(n log n) with bounding box |
| `07_3D.cpp` | 3D point, cross product, planes, distances, line-plane, rotation about an axis, volumes, sphere |
| `08_Formulas.cpp` | formula sheet, Heron (stable), ternary search, real binary search, Simpson |
| `Tests/geometry_test.cpp` | random brute-force tests for all of the above |

Tags on every function: **[EXACT]** = only `+ − ×` and signs, exact on integers
(use `typedef ll T`). **[LD]** = builds new points with `/` or `sqrt`: needs `typedef ld T`.

---

## 3. Type and EPS — decide BEFORE coding

| Input | Question | Do |
|---|---|---|
| integers | yes/no, count, compare, 2·area | `typedef ll T;` only [EXACT] functions |
| integers | length, point, angle, area/2 | `typedef ld T;` (default) |
| decimals | anything | `typedef ld T;`, pick EPS from the table in `00_Base` |
| both kinds in one problem | | keep `ld`; with coords ≤ ~1e9 integer cross products are still exact in 80-bit long double |

EPS rules:
- Compare with `sgn(x)`, never `x == 0` on doubles.
- Compare **squared** distances (`dist2`) — no sqrt, exact on integers.
- "touching counts" vs "strictly" = the `sgn(...) >= 0` vs `> 0` decision. Read the statement.
- Output: `printLd(x, d)` so −0.000 never appears. Print ≥ 9 decimals unless told.
- Loops of binary/ternary search: fixed 100–200 iterations, not `while (hi − lo > EPS)`.

---

## 4. Edge-case checklist (go down it before submitting)

| # | Case | Symptom if forgotten | Where handled |
|---|---|---|---|
| 1 | **collinear** points (3 on a line, all on a line) | hull wrong, orient 0 treated as a turn, circumcircle /0 | `ccw == 0` branches; `convexHull(keepCollinear)`; `circumcircle` returns false |
| 2 | **parallel / same** lines | division by 0 → NaN/inf | `lineLine` returns 0 / −1; `intersectParams` false |
| 3 | **touching** (segment endpoint, tangent circle, point on boundary) | off-by-one answers | `segIntersects` vs `segProperCross`; `inPolygon` returns 0; circle functions return 1 point |
| 4 | **degenerate** (a == b, n < 3, r = 0, duplicate points) | 0/0, empty hull, crash | statements usually promise; else check first; hull dedups |
| 5 | **EPS** too big/small | WA on precision tests | table in `00_Base` |
| 6 | **overflow** (coords 1e9 → cross 8e18; one more × → __int128) | random WA on big tests | table in `00_Base`, `crossSign128` |
| 7 | **−0.000** output | WA on exact-output judges | `printLd` |
| 8 | **radians vs degrees** | everything off | `toRad`, `toDeg` |
| 9 | `sqrt`/`acos` of slightly invalid value | NaN | `safeSqrt`, `safeAcos` |
| 10 | **CW vs CCW** input polygon | negative area, `inConvex`/half-planes wrong | `makeCCW` |
| 11 | **unbounded** region | half-plane gives garbage | `addBox` |
| 12 | `long double` on Apple Silicon = `double` | local ≠ judge | test exact parts in `ll` |
| 13 | **32-bit judge**: no `__int128` | compile error on the `typedef` line | guarded by `#ifdef __SIZEOF_INT128__`; `crossSign128`/`prodCmp` work without it. **Always submit with a 64-bit compiler (e.g. GNU G++20 64 bit).** |

---

## 5. Not in here (rare at ACPC level)

3D convex hull, Delaunay/Voronoi, union of many circles' area, segment-intersection
sweep (Bentley–Ottmann), polygon triangulation. If one shows up, it's a hard problem.
