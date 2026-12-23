/* cf-test
purpose = "A virtual base without a default constructor does not delete an abstract intermediate constructor."
clauses = ["class.mi","class.default.ctor","class.abstract"]
mode = "run"
result = 42
*/
struct V {
  int n;
  V(int x) : n(x) {}
};
struct A : virtual V {
  virtual int get() = 0;
};
struct D : A {
  D() : V(42) {}
  int get() override { return n; }
};
int main() {
  D d;
  return d.get();
}
