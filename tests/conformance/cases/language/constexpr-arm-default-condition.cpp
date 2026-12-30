/* cf-test
purpose = "Evaluate a nested constant condition using default member initialization."
clauses = ["class.default.ctor", "stmt.if"]
mode = "run"
result = 42
*/
struct D {
  int n = 42;
  D() = default;
};
int main() {
  if constexpr (false) {
    if constexpr (D{}.n == 42) {
      ;
    }
  }
  return 42;
}
