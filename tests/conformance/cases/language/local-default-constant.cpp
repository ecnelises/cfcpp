/* cf-test
purpose = "Read constant scalars and constant subobjects without odr-using their automatic storage."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "run"
result = 42
*/
struct A {
  int n;
};
int sum(int a, int b, int c, int d) { return a + b + c + d; }
int main() {
  constexpr A s{10};
  const int x = 11;
  constexpr double y = 12;
  constexpr int a[2] = {4, 9};
  int sum(int = s.n, int = x, int = int(y), int = a[1]);
  return sum();
}
