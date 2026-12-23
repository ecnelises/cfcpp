/* cf-test
purpose = "A final derived override resolves conflicts between sibling overrides."
clauses = ["class.mi","class.virtual"]
mode = "run"
result = 42
*/
struct V {
  virtual int get() { return 1; }
};
struct L : virtual V {
  int get() override { return 2; }
};
struct R : virtual V {
  int get() override { return 3; }
};
struct D : L, R {
  int n = 42;
  int get() override { return n; }
};
int main() {
  D d;
  V *p = &d;
  return p->get();
}
