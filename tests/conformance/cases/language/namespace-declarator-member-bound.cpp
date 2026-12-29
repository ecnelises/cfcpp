/* cf-test
purpose = "Use a class constant in an out-of-class array definition."
clauses = ["basic.scope.namespace", "dcl.array"]
mode = "run"
result = 42
*/
struct C {
  static constexpr int n = 2;
  static int a[2];
};
int C::a[n] = {40, 2};
int main() { return C::a[0] + C::a[1]; }
