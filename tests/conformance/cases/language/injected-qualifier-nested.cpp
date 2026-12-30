/* cf-test
purpose = "Repeat both the outer and the inner class name in a qualifier."
clauses = ["class.qual"]
mode = "run"
result = 42
*/
struct R {
  struct B {
    enum Choice { no, yes };
    static constexpr int val = 42;
    using I = int;
    static int f() { return 42; }
  };
};
int main() { return R::R::B::B::val; }
