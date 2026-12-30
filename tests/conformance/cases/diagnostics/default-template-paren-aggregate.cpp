/* cf-test
purpose = "Check the constructor set before parenthesized aggregate initialization."
clauses = ["temp.inst", "class.default.ctor"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct Delay {
  static_assert(sizeof(T) == 0); // cf-fail
  using type = T;
};
struct B {
  template<class T = int, class = typename Delay<T>::type> B();
  B(int) {};
};
struct C : B {};
int main() {
  C c(42);
  return 42;
}
