/* cf-test
purpose = "A second containing class can leave a member constructor template uninstantiated."
clauses = ["temp.inst", "class.default.ctor"]
mode = "run"
result = 42
*/
template<class T> struct Bad {
  static_assert(sizeof(T) == 0);
  using type = T;
};
struct B {
  template<class T = int, class = typename Bad<T>::type> B();
  B(int) {};
};
struct H {
  B b;
};
struct C {
  H h;
};
int main() { return 42; }
