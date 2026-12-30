/* cf-test
purpose = "Define a static data member template out of class."
clauses = ["temp.decls", "class.static.data"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
struct Holder {
  template<class T> static const T x;
};
template<class T> constexpr T Holder::x;
int main() { return Holder::x<X>.n; }
