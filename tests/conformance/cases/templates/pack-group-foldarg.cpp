/* cf-test
purpose = "Separate the angle of an expanded class template argument from a right shift in its operand."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<int N> struct Tag {
  static constexpr int value = N;
};
template<class... T> int visit() { return (T::value + ... + 40); }
template<int... Ns> int test() {
  int result[] = {visit<Tag<((Ns >> 1) < 5)>...>()};
  return result[0];
}
int main() { return test<2, 3, 19>(); }
