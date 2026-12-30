/* cf-test
purpose = "Use a default member initializer in the substituted class."
clauses = ["dcl.constexpr", "dcl.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> constexpr T x;
int main() { return x<X>.n; }
