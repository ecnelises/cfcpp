/* cf-test
purpose = "Call a user-provided constexpr default constructor."
clauses = ["dcl.constexpr", "dcl.init"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X() : n(42) {}
};
template<class T> constexpr T x;
int main() { return x<X>.n; }
