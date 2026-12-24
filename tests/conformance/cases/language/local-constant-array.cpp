/* cf-test
purpose = "Use the results of manifest constant evaluation for a local array"
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
constexpr int func() {
  if consteval {
    return 21;
  } else {
    return 1;
  }
}
int main() {
  constexpr int a[]{func(), func()};
  return a[0] + a[1];
}
