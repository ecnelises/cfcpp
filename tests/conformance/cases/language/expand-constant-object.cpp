/* cf-test
purpose = "Materialize a constant record in each instantiation"
clauses = ["stmt.expand", "expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  int n;
};
constexpr S f() {
  if consteval {
    return {42};
  } else {
    return {0};
  }
}
int main() {
  template for (constexpr S x : {f()}) { return x.n; }
  return 0;
}
