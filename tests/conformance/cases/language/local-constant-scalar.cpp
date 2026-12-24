/* cf-test
purpose = "Bind a local constant reference to a materialized scalar"
clauses = ["expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
constexpr int f() {
  if consteval {
    return 42;
  } else {
    return 2;
  }
}
int main() {
  constexpr const int &x = f();
  return x;
}
