/* cf-test
purpose = "An explicitly defaulted constructor needs the base constructor template at class completion."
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
struct C : B {
  C() = default;
  C(int v) : B(v) {}
};
int main() { return 42; }
