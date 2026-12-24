/* cf-test
purpose = "Bind a constant reference to a lifetime-extended record"
clauses = ["expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
struct X {
  int x;
};
constexpr X f() {
  if consteval {
    return {42};
  } else {
    return {2};
  }
}
int main() {
  constexpr const X &x = f();
  return x.x;
}
