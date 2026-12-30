/* cf-test
purpose = "Obtain the variable type from the enclosing class template."
clauses = ["class.static.data"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class U> struct Holder {
  template<class T> static constexpr U x;
};
int main() { return Holder<X>::x<int>.n; }
