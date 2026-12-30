/* cf-test
purpose = "Instantiating the class definition checks its explicitly defaulted constructor with a dependent base."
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
template<class T> struct X : T {
  X() = default;
};
using C = X<B>;
int main() { return sizeof(C) > 0 ? 42 : 0; }
