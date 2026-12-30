/* cf-test
purpose = "Read a mutable subobject at runtime after constant initialization."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  mutable int n = 42;
};
template<class T> constexpr T x;
int main() { return x<X>.n; }
