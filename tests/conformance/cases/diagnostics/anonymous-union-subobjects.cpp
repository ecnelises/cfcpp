/* cf-test
purpose = "Require complete initialization of nested active class values."
clauses = ["class.union.anon","basic.memobj","expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
struct A {
  struct X {
    int i, j;
  };
  struct Y {
    X x1, x2;
  };
  union {
    int i;
    int arr[4];
    Y y;
  };
};
constexpr A v = []() { // cf-fail
  A a;
  a.y.x1.i = 40;
  a.y.x2.j = 2;
  return a;
}();
