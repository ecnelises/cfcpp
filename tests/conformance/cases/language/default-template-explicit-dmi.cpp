/* cf-test
purpose = "An explicitly defaulted constructor can use a member initializer with an argument."
clauses = ["temp.inst", "class.base.init"]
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
struct C {
  B b{1};
  C() = default;
};
int main() {
  C c;
  return 42;
}
