/* cf-test
purpose = "Use a member declared later in the enclosing class from a demanded function."
clauses = ["temp.point", "class.mem"]
mode = "run"
result = 42
*/
template<class T> int read() { return T::value; }
struct Container {
  using Key = Container;
  inline static int n = read<Key>();
  static constexpr int value = 42;
};
int main() { return Container::n; }
