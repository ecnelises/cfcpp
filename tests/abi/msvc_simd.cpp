// Minimal intrinsic declarations exercise the ABI without requiring
// intrinsics for arithmetic. The reference compiler recognizes both the
// attribute and these types' intrinsic names.
#include <stdarg.h>

union __declspec(intrin_type) __declspec(align(16)) __m128i {
  int lane[4];
};
union __declspec(intrin_type) __declspec(align(16)) __m128 {
  float lane[4];
};
struct __declspec(intrin_type) __declspec(align(16)) __m128d {
  double lane[2];
};

struct Pair {
  __m128i a;
  __m128i b;
};
struct Holder {
  int n;
  __m128i get(int) const;
  __m128i __vectorcall update(__m128i) const;
  static __m128i echo(__m128i);
};

__m128i pass(int, __m128i, double, int, float);
__m128d scale(__m128d, int);
__m128i collect(int, ...);
__m128 __vectorcall rotate(int, __m128, float, __m128, double, __m128);
Pair __vectorcall combine(Pair, double, int, __m128i);
int __vectorcall spill(__m128i, __m128i, __m128i, __m128i, __m128i, Pair,
                       __m128i);

#ifdef PROVIDER
__m128i pass(int x, __m128i a, double y, int z, float w) {
  a.lane[0] += x;
  a.lane[1] += int(y);
  a.lane[2] += z;
  a.lane[3] += int(w);
  return a;
}
__m128d scale(__m128d x, int n) {
  x.lane[0] *= n;
  x.lane[1] += n;
  return x;
}
__m128i Holder::get(int v) const { return {{n, v, n + v, 42}}; }
__m128i __vectorcall Holder::update(__m128i x) const {
  x.lane[2] += n;
  return x;
}
__m128i Holder::echo(__m128i x) { return x; }
__m128i collect(int x, ...) {
  va_list ap;
  va_start(ap, x);
  int a = va_arg(ap, int);
  double b = va_arg(ap, double);
  int c = va_arg(ap, int);
  int d = va_arg(ap, int);
  va_end(ap);
  return {{x + a, int(b), c, d}};
}
__m128 __vectorcall rotate(int x, __m128 a, float y, __m128 b, double z,
                           __m128 c) {
  return {{a.lane[3] + x, b.lane[2] + y, c.lane[1] + float(z), c.lane[0]}};
}
Pair __vectorcall combine(Pair p, double y, int z, __m128i a) {
  p.a.lane[2] += a.lane[1] + int(y);
  p.b.lane[3] += a.lane[3] + z;
  return p;
}
int __vectorcall spill(__m128i a, __m128i b, __m128i c, __m128i d, __m128i e,
                       Pair p, __m128i f) {
  return a.lane[0] + b.lane[1] + c.lane[2] + d.lane[3] + e.lane[0] +
         p.a.lane[1] + p.b.lane[2] + f.lane[3];
}
#else
int main() {
  __m128i x{{1, 2, 3, 4}};
  __m128i r = pass(10, x, 20., 30, 40.f);
  if (r.lane[0] != 11 || r.lane[1] != 22 || r.lane[2] != 33 ||
      r.lane[3] != 44 || x.lane[0] != 1)
    return 1;
  auto fp = &scale;
  __m128d dv{{3.5, 12.}};
  __m128d dr = fp(dv, 4);
  if (dr.lane[0] != 14. || dr.lane[1] != 16. || dv.lane[0] != 3.5)
    return 2;
  Holder h{7};
  __m128i m = h.get(12);
  if (m.lane[0] != 7 || m.lane[1] != 12 || m.lane[2] != 19 || m.lane[3] != 42)
    return 3;
  __m128i updated = h.update(x);
  if (updated.lane[2] != 10 || Holder::echo(updated).lane[0] != 1)
    return 8;
  __m128i q = collect(3, 4, 8., 9, 10);
  if (q.lane[0] != 7 || q.lane[1] != 8 || q.lane[2] != 9 || q.lane[3] != 10)
    return 4;
  __m128 a{{1, 2, 3, 4}}, b{{5, 6, 7, 8}}, c{{9, 10, 11, 12}};
  auto vec = &rotate;
  __m128 v = vec(10, a, 20.f, b, 30., c);
  if (v.lane[0] != 14 || v.lane[1] != 27 || v.lane[2] != 40 || v.lane[3] != 9)
    return 5;
  Pair p{x, r};
  Pair t = combine(p, 6., 13, x);
  if (t.a.lane[2] != 11 || t.b.lane[3] != 61 || p.a.lane[2] != 3 ||
      p.b.lane[3] != 44)
    return 6;
  if (spill(x, x, x, x, x, p, r) != 90)
    return 7;
  return 42;
}
#endif
