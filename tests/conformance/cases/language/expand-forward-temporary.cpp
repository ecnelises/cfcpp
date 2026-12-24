/* cf-test
purpose = "Keep each constant temporary alive for its body"
clauses = ["stmt.expand", "expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int i;
  constexpr X(int x) : i(x) {}
  constexpr ~X() {}
};
constexpr X f() {
  if consteval {
    return 42;
  } else {
    return 0;
  }
}
int main() {
  int n = 0;
  template for (constexpr auto &&i : {f()}) { n = i.i; }
  return n;
}
