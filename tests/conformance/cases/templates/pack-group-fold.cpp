/* cf-test
purpose = "Recognize a template delimiter before a list expansion with a non-name relational operand."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<int N> struct Tag {
  static constexpr int value = N;
};
template<class... T> int visit() { return (T::value + ... + 39); }
template<int... Ns> int test() {
  int result[] = {visit<Tag<(1 < Ns)>...>()};
  return result[0];
}
int main() { return test<2, 3, 19>(); }
