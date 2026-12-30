/* cf-test
purpose = "A user-defined constructor initializing its member with an argument has no need for default construction."
clauses = ["temp.inst", "class.base.init"]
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
  H(int i) : b(i) {}
};
int main() { return 42; }
