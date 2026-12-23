/* cf-test
purpose = "Bind an unknown scalar reference without reading its value."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
constexpr int answer(const int &) { return 42; }
int get(int &v) {
  static_assert(answer(v) == 42);
  return v;
}
int main() {
  int x = 42;
  return get(x);
}
