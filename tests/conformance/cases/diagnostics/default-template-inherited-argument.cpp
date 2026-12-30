/* cf-test
purpose = "Overload resolution for an inherited constructor requires the derived implicit default declaration."
clauses = ["temp.inst", "class.inhctor.init"]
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
  D d(4);
  return 42;
}
