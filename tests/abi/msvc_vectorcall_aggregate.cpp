// Follow Microsoft's vectorcall register assignment across a binary
// boundary. The examples use scalar float and double elements only.
struct One {
  float x;
};
struct Pair {
  float x, y;
};
struct Triple {
  float x, y, z;
};
struct Quad {
  float x, y, z, w;
};
struct Wide {
  double x, y, z, w;
};
struct Array {
  float a[2];
};
struct Nested {
  Array xy;
  float z;
};
struct Derived : Pair {
  float z;
};
union Values {
  float a[2];
  float f;
};
struct Mixed {
  float x;
  int y;
};
struct Large {
  float a, b, c, d, e;
};
struct Holder {
  int bias;
  Pair __vectorcall make(int, float, double) const;
};
using Transform = Triple(__vectorcall *)(Pair, float, Triple);
extern "C" float __vectorcall split(Pair, float, Triple);
extern "C" float __vectorcall late(int, int, int, int, int, int, Pair, int);
extern "C" float __vectorcall spill(Quad, Triple, Pair, One);
extern "C" float __vectorcall by_address(Pair, float, float, float, float,
                                         float, float, float);
extern "C" float __vectorcall on_stack(float, float, float, float, float, float,
                                       Pair, float);
extern "C" float __vectorcall after_integer(int, One, float, Pair);
extern "C" double __vectorcall doubles(Wide, double, One, double);
extern "C" float __vectorcall layouts(Nested, Derived, Values, Mixed);
Pair __vectorcall reverse(float, float, float);
Wide __vectorcall roundtrip(Wide, Pair, int);
Large __vectorcall memory(Pair, float, float, int, float, int);
Triple __vectorcall transform(Pair, float, Triple);
Triple invoke(Transform);
Transform lookup();

#ifdef PROVIDER
// The scalar reserves XMM1. The pair occupies XMM0 and XMM2.
extern "C" float __vectorcall split(Pair a, float b, Triple c) {
  return a.x + 2 * a.y + 3 * b + 4 * c.x + 5 * c.y + 6 * c.z;
}
extern "C" float __vectorcall late(int a, int b, int c, int d, int e, int f,
                                   Pair g, int h) {
  return a + b + c + d + e + f + 7 * g.x + 8 * g.y + 9 * h;
}
// Four registers for a leave two. b spills as a whole, c fits, d spills.
extern "C" float __vectorcall spill(Quad a, Triple b, Pair c, One d) {
  b.y += 1;
  d.x -= 1;
  return a.x + 2 * a.y + 3 * a.z + 4 * a.w + 5 * b.x + 6 * b.y + 7 * b.z +
         8 * c.x + 9 * c.y + 10 * d.x;
}
extern "C" float __vectorcall by_address(Pair a, float b, float c, float d,
                                         float e, float f, float g, float h) {
  return a.x + a.y - b - c - d - e - f - g - h;
}
extern "C" float __vectorcall on_stack(float a, float b, float c, float d,
                                       float e, float f, Pair g, float h) {
  return a + b + c + d + e + f + g.x - g.y + h;
}
extern "C" float __vectorcall after_integer(int a, One b, float c, Pair d) {
  return a + 2 * b.x + 3 * c + 4 * d.x + 5 * d.y;
}
extern "C" double __vectorcall doubles(Wide a, double b, One c, double d) {
  return a.x + 2 * a.y + 3 * a.z + 4 * a.w + 5 * b + 6 * c.x + 7 * d;
}
extern "C" float __vectorcall layouts(Nested a, Derived b, Values c, Mixed d) {
  return a.xy.a[0] + 2 * a.xy.a[1] + 3 * a.z + 4 * b.x + 5 * b.y + 6 * b.z +
         7 * c.a[0] + 8 * c.a[1] + 9 * d.x + 10 * d.y;
}
Pair __vectorcall reverse(float x, float y, float z) { return {y - z, x - z}; }
Pair Holder::make(int x, float y, double z) const {
  return {float(bias + x), y + float(z)};
}
Wide __vectorcall roundtrip(Wide a, Pair b, int c) {
  return {a.x + b.x, a.y + b.y, a.z + c, a.w};
}
// Five floats require a real return buffer. It consumes the first slot.
Large __vectorcall memory(Pair a, float x, float y, int i, float z, int j) {
  return {a.x, a.y, x + i, y, z + j};
}
Triple __vectorcall transform(Pair a, float b, Triple c) {
  return {a.y + c.x, b + c.y, a.x + c.z};
}
Triple invoke(Transform f) { return f({1, 2}, 3, {4, 5, 6}); }
Transform lookup() { return &transform; }
#else
Triple __vectorcall local(Pair a, float b, Triple c) {
  return {c.z - a.x, c.y - b, c.x - a.y};
}
int main() {
  if (split({1, 2}, 3, {4, 5, 6}) != 91)
    return 1;
  if (late(1, 2, 3, 4, 5, 6, {7, 8}, 9) != 215)
    return 2;
  Triple b{5, 6, 7};
  One d{10};
  if (spill({1, 2, 3, 4}, b, {8, 9}, d) != 381 || b.y != 6 || d.x != 10)
    return 3;
  if (by_address({1, 2}, 3, 4, 5, 6, 7, 8, 9) != -39)
    return 4;
  if (on_stack(1, 2, 3, 4, 5, 6, {7, 8}, 9) != 29)
    return 5;
  if (after_integer(1, {2}, 3, {4, 5}) != 55)
    return 6;
  if (doubles({1, 2, 3, 4}, 5, {6}, 7) != 140)
    return 7;
  Values v{{7, 8}};
  if (layouts({{{1, 2}}, 3}, {{4, 5}, 6}, v, {9, 10}) != 385)
    return 8;
  Pair p = reverse(13, 17, 2);
  if (p.x != 15 || p.y != 11)
    return 9;
  Holder h{2};
  Pair q = h.make(40, 6, 9);
  if (q.x != 42 || q.y != 15)
    return 10;
  Wide w = roundtrip({1, 2, 3, 4}, {8, 16}, 32);
  if (w.x != 9 || w.y != 18 || w.z != 35 || w.w != 4)
    return 11;
  Large r = memory({1, 2}, 3, 4, 5, 6, 7);
  if (r.a != 1 || r.b != 2 || r.c != 8 || r.d != 4 || r.e != 13)
    return 12;
  Triple a = invoke(local);
  if (a.x != 5 || a.y != 2 || a.z != 2)
    return 13;
  Triple t = lookup()({1, 2}, 3, {4, 5, 6});
  if (t.x != 6 || t.y != 8 || t.z != 7)
    return 14;
  return 42;
}
#endif
