/* cf-test
purpose = "Naming a specialization does not instantiate its explicitly defaulted constructor."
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
template<class T> struct X : T {
  X() = default;
};
using C = X<B>;
int main() { return 42; }
