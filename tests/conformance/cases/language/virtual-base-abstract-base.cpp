/* cf-test
purpose = "A user-provided abstract-class constructor need not initialize a virtual base."
clauses = ["class.mi","class.base.init","class.abstract"]
mode = "run"
result = 42
*/
struct V {
  int n;
  V(int x) : n(x) {}
};
struct A : virtual V {
  A() {}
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
