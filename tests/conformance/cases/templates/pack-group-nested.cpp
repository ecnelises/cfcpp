/* cf-test
purpose = "A nested class template-id can supply the pattern before an ellipsis and a closing angle."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<int N> struct Tag {
  static constexpr int value = N;
};
template<class... T> int visit() { return (T::value + ... + 40); }
template<int... Ns> int test() {
  int result[] = {visit<Tag<(Ns < 10)>...>()};
  return result[0];
}
int main() { return test<2, 3, 19>(); }
