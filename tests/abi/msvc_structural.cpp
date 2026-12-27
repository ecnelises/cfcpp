// Structural values share the enclosing name table, but a parameter
// object's own external name starts with fresh back references.
namespace sample {
struct Point { int x, y; };
struct Region : Point { Point limit; };
struct Matrix { int v[2][2]; };
struct Tag { bool live; unsigned flags : 5; signed int n : 4; };
enum class Shade : signed char { dark = -3, light = 2 };
struct Pixel { Shade tone; float level; double scale; };
union Choice { unsigned x; int y; };
struct Source { const int *p; int &v; int (*f)(int); };
struct Empty {};
extern int origin;
int step(int);

template<Point P> int sum() { return P.x + P.y; }
template<auto P> int projection() { return P.x - P.y; }
template<Point P, Point Q> int distance() { return Q.y - P.x; }
template<Region R> int region() { return R.x + R.limit.y; }
template<Matrix A> int matrix() { return A.v[0][1] + A.v[1][0]; }
template<Tag T> int tag() { return T.live ? T.flags - T.n : 0; }
template<Pixel P> int pixel() {
  return int(P.tone) + int(P.level * P.scale);
}
template<Choice C> int select() { return 42; }
template<Source S> int read() { return S.f(*S.p + S.v); }
template<Empty> int empty() { return 42; }
template<Point P> struct Marker {};
int marker(Marker<Point{20, 22}>);
const Point *remote();

#ifdef PROVIDER
template<Point P> const Point *address() { return &P; }
int origin = 20;
int step(int n) { return n + 2; }
int marker(Marker<Point{20, 22}>) { return 42; }
const Point *remote() { return address<Point{20, 22}>(); }
#define INSTANCE template
#else
template<Point P> const Point *local() { return &P; }
#define INSTANCE extern template
#endif

INSTANCE int sum<Point{-2, 44}>();
INSTANCE int projection<Point{40, -2}>();
INSTANCE int distance<Point{8, 1}, Point{3, 50}>();
INSTANCE int region<Region{{39, 1}, {2, 3}}>();
INSTANCE int matrix<Matrix{{{1, 47}, {-5, 0}}}>();
INSTANCE int tag<Tag{true, 31, -7}>();
INSTANCE int pixel<Pixel{Shade::dark, 1.5f, 30.0}>();
INSTANCE int select<Choice{.x = 2}>();
INSTANCE int select<Choice{.y = 2}>();
INSTANCE int read<Source{&origin, origin, step}>();
INSTANCE int empty<Empty{}>();
} // namespace sample

#ifndef PROVIDER
int main() {
  using namespace sample;
  if (sum<Point{-2, 44}>() != 42 || projection<Point{40, -2}>() != 42 ||
      distance<Point{8, 1}, Point{3, 50}>() != 42)
    return 1;
  if (region<Region{{39, 1}, {2, 3}}>() != 42 ||
      matrix<Matrix{{{1, 47}, {-5, 0}}}>() != 42)
    return 2;
  if (tag<Tag{true, 31, -7}>() != 38 ||
      pixel<Pixel{Shade::dark, 1.5f, 30.0}>() != 42)
    return 3;
  if (select<Choice{.x = 2}>() != 42 || select<Choice{.y = 2}>() != 42 ||
      &select<Choice{.x = 2}> == &select<Choice{.y = 2}>)
    return 4;
  if (read<Source{&origin, origin, step}>() != 42 ||
      empty<Empty{}>() != 42 || marker({}) != 42)
    return 5;
  if (remote() != local<Point{20, 22}>() || remote()->y != 22)
    return 6;
  return 42;
}
#endif
