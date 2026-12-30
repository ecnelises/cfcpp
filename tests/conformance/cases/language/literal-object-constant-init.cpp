/* cf-test
purpose = "Keep a constant-initialized class object with a runtime destructor."
clauses = ["dcl.constexpr", "dcl.constinit"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  ~X() {}
};
constinit X x{};
int main() { return x.n; }
