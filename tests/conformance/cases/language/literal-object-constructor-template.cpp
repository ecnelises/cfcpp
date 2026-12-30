/* cf-test
purpose = "Recognize a constexpr constructor template before its first specialization."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
struct X {
  int n;
  template<class T = int> constexpr X(T t = 42) : n(t) {}
};
constexpr X v{};
int main() { return 42; }
