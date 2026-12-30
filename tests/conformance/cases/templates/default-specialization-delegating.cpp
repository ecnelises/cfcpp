/* cf-test
purpose = "Follow a delegating default constructor."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X() : X(42) {}
  constexpr X(int n) : n(n) {}
};
template<class T> constexpr T x;
int main() { return x<X>.n; }
