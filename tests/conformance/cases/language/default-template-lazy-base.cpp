/* cf-test
purpose = "A plain derived definition does not use the default argument of a constructor template."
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
struct D : B {};
int main() { return 42; }
