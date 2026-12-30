/* cf-test
purpose = "Apply an in-class defaulted constructor."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
  constexpr X() = default;
};
template<class T> constexpr T x;
int main() { return x<X>.n; }
