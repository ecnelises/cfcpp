/* cf-test
purpose = "A direct-initialization overload set can require implicit default constructor deletion status."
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
};
void test(const C &c) {
  C x(c);
  (void)&x;
}
int main() { return 42; }
