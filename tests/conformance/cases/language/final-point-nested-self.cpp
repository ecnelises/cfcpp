/* cf-test
purpose = "Preserve a nested request made from the enclosing class."
clauses = ["temp.point", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int raw() { return T::value; }
template<class T> int read() { return raw<T>(); }
struct Container {
  using Key = Container;
  inline static int n = read<Key>();
  static constexpr int value = 42;
};
int main() { return Container::n; }
