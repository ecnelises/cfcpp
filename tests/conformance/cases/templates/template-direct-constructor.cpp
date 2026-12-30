/* cf-test
purpose = "Pass multiple expressions to a constructor in direct initialization."
clauses = ["dcl.ambig.res", "over.match.ctor"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X(int a, int b) : n(a + b) {}
};
template<class T> constexpr T v(20, 22);
int main() { return v<X>.n; }
