/* cf-test
purpose = "An explicitly defaulted constructor needs member constructor viability at class completion."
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
struct C {
  B b;
  C() = default;
  C(int a) : b(a) {}
};
int main() { return 42; }
