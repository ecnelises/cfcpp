/* cf-test
purpose = "A user-provided non-default constructor suppresses the implicit default when copying."
clauses = ["temp.inst", "class.default.ctor"]
mode = "run"
result = 42
*/
template<class T> struct Delay {
  static_assert(sizeof(T) == 0);
  using type = T;
};
struct B {
  template<class T = int, class = typename Delay<T>::type> B();
  B(int) {};
};
struct C : B {
  C(int v) : B(v) {}
};
void test(const C &c) {
  C x(c);
  (void)&x;
}
int main() { return 42; }
