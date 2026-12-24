/* cf-test
purpose = "Grant access where a private template argument is named."
clauses = ["temp.arg.template", "class.access.general"]
mode = "run"
result = 42
years = [26]
*/
template <template <class> auto V> int apply() { return V<int>; }
class A {
  template <class> static constexpr int v = 42;

public:
  static int test() { return apply<v>(); }
};
int main() { return A::test(); }
