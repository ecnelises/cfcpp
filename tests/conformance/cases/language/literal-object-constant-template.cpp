/* cf-test
purpose = "Constant-initialize a variable template with a runtime destructor."
clauses = ["dcl.constexpr", "dcl.constinit"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  ~X() {}
};
template<class T> constinit T x{};
int main() { return x<X>.n; }
