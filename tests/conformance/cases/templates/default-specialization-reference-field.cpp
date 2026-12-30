/* cf-test
purpose = "Bind a reference member to a constant object."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
constexpr int r = 42;
struct X {
  const int &n = r;
};
template<class T> constexpr T x;
int main() { return x<X>.n; }
