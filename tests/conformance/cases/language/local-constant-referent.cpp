/* cf-test
purpose = "Keep the identity of the global selected during constant evaluation"
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
constexpr int arr[]{1, 42};
constexpr const int &f() {
  if consteval {
    return arr[1];
  } else {
    return arr[0];
  }
}
int main() {
  constexpr auto &v = f();
  return v;
}
