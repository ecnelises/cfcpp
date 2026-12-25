/* cf-test
purpose = "A failed function type inside alignas cannot extend a local scope."
clauses = ["basic.scope.block", "dcl.align"]
mode = "run"
result = 42
*/
int main() {
  int value = 42;
  {
    constexpr int value = 4;
    alignas(int(value) * 2) int slot = value;
    if (slot != 4) return 0;
  }
  return value;
}
