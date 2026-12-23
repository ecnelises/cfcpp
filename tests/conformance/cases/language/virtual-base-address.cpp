/* cf-test
purpose = "Every base conversion in a diamond identifies one common object."
clauses = ["class.mi","conv.ptr"]
mode = "run"
result = 42
*/
struct V {
  int n = 1;
};
struct L : virtual public V {
  int l = 2;
};
struct R : public virtual V {
  int r = 3;
};
struct D : L, R {};
int main() {
  D d;
  L *l = &d;
  R *r = &d;
  V *x = l;
  V *y = r;
  V *z = &d;
  return x == y && y == z && x->n + d.l + d.r == 6 ? 42 : 1;
}
