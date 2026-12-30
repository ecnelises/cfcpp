/* cf-test
purpose = "Layout of a class with an implicit derived default does not require its implicit definition."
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
struct C : B {};
int main() { return sizeof(C) > 0 ? 42 : 0; }
