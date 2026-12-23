/* cf-test
purpose = "Explicit flat and designated clauses supersede the array member initializer."
clauses = ["dcl.init.aggr","class.mem"]
mode = "run"
result = 42
*/
struct X {
  int k = 0;
  int a[2]{0, 0};
};
int main() {
  X x{1, 2, 40};
  X y{.a = {2, 40}};
  return y.a[0] + x.a[1];
}
