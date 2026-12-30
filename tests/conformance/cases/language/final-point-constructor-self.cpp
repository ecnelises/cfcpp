/* cf-test
purpose = "Use the completed enclosing class from a constructor template initializer."
clauses = ["temp.inst", "class.base.init"]
mode = "run"
result = 42
*/
struct Holder {
  int n;
  template<class T> Holder(T *) : n(T::value) {}
};
struct Container {
  using Key = Container;
  inline static int n = Holder((Key *)0).n;
  static constexpr int value = 42;
};
int main() { return Container::n; }
