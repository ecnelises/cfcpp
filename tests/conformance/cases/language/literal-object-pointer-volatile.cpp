/* cf-test
purpose = "A pointer to volatile data need not be a volatile pointer."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  volatile int *p = nullptr;
};
constexpr X v{};
int main() { return 42; }
