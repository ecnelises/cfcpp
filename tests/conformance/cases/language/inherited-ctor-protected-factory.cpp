/* cf-test
purpose = "A derived factory can invoke a protected constructor inherited through a second base"
clauses = ["class.inhctor.init", "class.protected", "namespace.udecl"]
mode = "run"
result = 42
*/
struct Base {
protected:
  int n;
  Base(int i) : n(i) {}
};
struct Middle : Base {
protected:
  using Base::Base;
};
struct Derived : Middle {
  static Derived make() { return {42}; }
  int value() { return n; }
protected:
  using Middle::Middle;
};
int main() { return Derived::make().value(); }
