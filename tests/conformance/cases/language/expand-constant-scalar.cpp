/* cf-test
purpose = "A scalar iteration variable keeps its constant initializer"
clauses = ["stmt.expand", "expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
constexpr int f() {
  if consteval {
    return 42;
  } else {
    return 0;
  }
}
int main() {
  template for (constexpr int x : {f()}) { return *&x; }
  return 0;
}
