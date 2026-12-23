/* cf-test
purpose = "Branches may inherit two virtual bases in opposite order."
clauses = ["class.mi","class.base.init"]
mode = "run"
result = 42
*/
struct V {
  int n = 42;
  virtual int f() { return n; }
};
struct W {
  int n = 5;
};
struct L : virtual V, virtual W {};
struct R : virtual W, virtual V {};
struct D : L, R {
  int k = 1;
};
int main() {
  D d;
  L &l = d;
  R &r = d;
  W *w = &r;
  V *v = &l;
  return w->n == 5 && w == static_cast<W *>(&l) ? v->f() : 1;
}
