# Eclips3

Geometry, coordinate systems and time for C++17: points, vectors,
quaternions, matrices, shapes and the J2000 time scales, in double and float.
No dependencies beyond the standard library.

## Naming

A type name says its precision (`D` or `F`), its kind, and how many numbers it
stores. A variable's prefix says the same, so a `DPOINT3` is `dp3Location` and
an `FMATRIX44` is `fm44Transform`.

| Kind | Double | Float | Prefix | What it is |
|---|---|---|---|---|
| Storage | `DOUBLE2/3/4` | `FLOAT2/3/4` | `d2` | Numbers with no geometric meaning |
| Point | `DPOINT2/3/4` | `FPOINT2/3/4` | `dp3` | A location |
| Vector | `DVECTOR2/3/4` | `FVECTOR2/3/4` | `dv3` | A direction or a difference |
| Diagonal | `DDIAGONAL2/3/4` | `FDIAGONAL2/3/4` | `dd3` | Per-axis factors: a scale, half-widths, radii |
| Quaternion | `DQUAT4` | `FQUAT4` | `dq4` | A rotation |
| Matrix | `DMATRIX33/44` | `FMATRIX33/44` | `dm44` | A linear or affine transform |
| Cylindrical | `DCYLINDRICAL3` | `FCYLINDRICAL3` | `dc3` | Azimuth, height, radius |
| Geographic | `DGEOGRAPHIC3` | `FGEOGRAPHIC3` | `dg3` | Latitude, longitude, radius |
| Sphere | `DSPHERE4` | `FSPHERE4` | `ds4` | A centre and a radius |
| Ellipsoid | `DELLIPSOID6` | `FELLIPSOID6` | `de6` | A centre and three radii |
| Box | `DBOX6` | `FBOX6` | `db6` | An axis-aligned box, least and greatest corner |
| Ray | `DRAY6` | `FRAY6` | `dr6` | An origin and a direction |
| Plane | `DPLANE4` | `FPLANE4` | `dl4` | A normal and a distance |

Points and vectors are different types on purpose: two points subtract to a
vector, a vector moves a point, and points never add. A matrix moves a point
but only turns a vector.

Every type is plain data, laid out exactly as an array of its numbers, so a
`DPOINT3` can be handed to anything that expects `double[3]`. `Float ()` and
`Double ()` convert between the two precisions.

## Conventions

- The world is right-handed and Z-up: x east, y north, z up.
- Angles are radians, latitude and longitude included.
- Matrices are column-major, element `[column * N + row]`, and act on column
  vectors; a 4x4 matrix holds its translation in elements 12 to 14.
- `q1 * q2` and `m1 * m2` apply the right-hand rotation or transform first.
- A place on a cylinder or a sphere has a frame of its own: x east (along the
  azimuth), y north (along the axis), z up (away from the axis or the
  centre). A negative radius puts the place on the inside, facing in.

## Time

`Eclips3/Chrono.h` works in 64-bit integers named by their prefix:

| Prefix | Counts | Since |
|---|---|---|
| `dt` | milliseconds | 1970-01-01 00:00:00 UTC (Unix time) |
| `tm` | 1/64 s | 1601-01-01 00:00:00 UTC |
| `tt` | 1/64 s of TT | J2000.0 (2000-01-01 12:00:00 TT) |
| `dtx` | 1/64 s | an offset or a period |

`dt` and `tm` are civil time and skip leap seconds; `tt` counts every second,
so converting adds back each leap second since 2000. `CIVIL` is a calendar
breakdown (year, month, day, weekday, hour, minute, second, fraction).
`Phase` gives how far a cycle is into its period, in exact ticks, at any date.

The leap-second table ends at 2017-01-01 and must be extended when IERS
announces a new one.

## Building

```sh
cmake -S . -B builds
cmake --build builds --config Release
ctest --test-dir builds -C Release
```

To use it from another CMake project:

```cmake
add_subdirectory (Eclips3)
target_link_libraries (MyTarget PRIVATE Eclips3::Eclips3)
```

or install it and use `find_package (Eclips3)`.

## License

Apache 2.0. See `LICENSE` and `NOTICE`.
