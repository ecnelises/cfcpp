/* cf-test
purpose = "Default initialization of the containing class instantiates the required default template argument."
clauses = ["temp.inst", "class.default.ctor"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct Deferred {
  static_assert(sizeof(T) == 0); // cf-fail
  using type = int;
};
struct B {
  template<class T = int, class = typename Deferred<T>::type> B();
  B(int) {};
};
struct D : B {
  using B::B;
};
struct Holder {
  B b;
};
int main() {
  Holder h;
  return 42;
}
