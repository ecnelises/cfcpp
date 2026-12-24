/* cf-test
purpose = "Destroy the local object once when the immediate result is copied into it"
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
int n;
struct X {
  int x;
  constexpr ~X() {
    if !consteval {
      n += x;
    }
  }
};
consteval X f() { return {21}; }
int get() {
  constexpr X x = f();
  return x.x;
}
int main() {
  int x = get();
  return x + n;
}
