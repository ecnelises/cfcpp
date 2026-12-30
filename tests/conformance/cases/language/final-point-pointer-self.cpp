/* cf-test
purpose = "Deduce an enclosing class through a pointer in an inline initializer."
clauses = ["temp.point", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> int read(T *) { return T::value; }
struct Container {
  using Key = Container;
  inline static int n = read((Key *)0);
  static constexpr int value = 42;
};
int main() { return Container::n; }
