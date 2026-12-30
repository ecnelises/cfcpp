/* cf-test
purpose = "Merely defining a class containing a member does not require that member's default construction."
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
int main() { return 42; }
