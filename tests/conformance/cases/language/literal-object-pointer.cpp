/* cf-test
purpose = "Allow pointers to the enclosing class without recursively inspecting the pointee."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  X *p = nullptr;
};
constexpr X v{};
int main() { return 42; }
