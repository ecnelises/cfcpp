/* cf-test
purpose = "Keep a constant-initialized array of classes with runtime destruction."
clauses = ["dcl.constexpr", "dcl.constinit"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  ~X() {}
};
constinit X x[2]{};
int main() { return x[1].n; }
