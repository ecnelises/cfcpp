/* cf-test
purpose = "A dynamic cross-cast traverses two branches sharing a virtual root."
clauses = ["class.mi","expr.dynamic.cast"]
mode = "run"
result = 42
*/
struct V {
  virtual int f() { return 1; }
};
struct L : virtual V {};
struct R : virtual V {
  int n = 42;
};
struct D : L, R {};
int main() {
  D d;
  L *l = &d;
  R *r = dynamic_cast<R *>(l);
  return r == static_cast<R *>(&d) ? r->n : 1;
}
