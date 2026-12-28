// Imported virtual members need a callable entry in tables emitted by the
// client. Include a secondary receiver and a hidden result after 'this'.
#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

struct Result {
  int a, b, c;
};
struct First {
  int x = 3;
  virtual API int bump(int n);
};
struct Second {
  int y = 5;
  virtual API Result collect(int a, double b, int c, int d) const;
  virtual API int update(int a, double b, int c, int d);
};
#ifdef PROVIDER
int First::bump(int n) { return x += n; }
Result Second::collect(int a, double b, int c, int d) const {
  return {y + a, int(b) + c, d};
}
int Second::update(int a, double b, int c, int d) {
  return y += a + int(b) + c + d;
}
#else
struct Both : First, Second {
  int z = 11;
};
int left(First *p) { return p->bump(4); }
Result read(const Second &p) { return p.collect(1, 2.0, 3, 4); }
int right(Second *p) { return p->update(1, 2.0, 3, 4); }
int main() {
  Both pair[2];
  Both &b = pair[1];
  if (left(&b) != 7 || pair[0].x != 3 || b.x != 7)
    return 1;
  auto r = read(b);
  if (r.a != 6 || r.b != 5 || r.c != 4)
    return 2;
  if (right(&b) != 15 || b.y != 15 || b.z != 11 || pair[0].y != 5)
    return 3;
  return b.x + b.y + r.a + r.b + r.c + pair[0].y;
}
#endif
