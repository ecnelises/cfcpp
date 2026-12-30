/* cf-test
purpose = "Completing a class specialization checks its defaulted constructor with a dependent field."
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
template<class T> struct X {
  T b;
  X() = default;
};
using C = X<B>;
int main() { return sizeof(C) > 0 ? 42 : 0; }
