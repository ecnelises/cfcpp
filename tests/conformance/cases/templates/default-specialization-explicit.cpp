/* cf-test
purpose = "Select an explicit constructor whose parameters have defaults."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  int n;
  explicit constexpr X(int i = 42) : n(i) {}
};
template<class T> constexpr T x;
int main() { return x<X>.n; }
