/* cf-test
purpose = "Use an argument as the member variable type."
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
int main() { return Holder::x<X>.n; }
