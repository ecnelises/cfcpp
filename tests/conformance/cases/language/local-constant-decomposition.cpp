/* cf-test
purpose = "Bind the members of the constant initial value"
clauses = ["expr.const"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int i;
};
constexpr X f() {
  if consteval {
    return {42};
  } else {
    return {2};
  }
}
int main() {
  constexpr auto [v] = f();
  return v;
}
