/* cf-test
purpose = "Match a redundant declaration of dependent element type."
clauses = ["class.static.data"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
struct Holder {
  template<class T> static constexpr T x;
};
template<class T> constexpr T Holder::x;
int main() { return Holder::x<X>.n; }
