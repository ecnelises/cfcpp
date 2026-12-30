/* cf-test
purpose = "Direct initialization can invoke an explicit constructor."
clauses = ["dcl.ambig.res", "over.match.ctor"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr explicit X(int v) : n(v) {}
};
template<class T> constexpr T value(42);
int main() { return value<X>.n; }
