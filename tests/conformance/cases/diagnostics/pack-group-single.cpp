/* cf-test
purpose = "A nested template-id contributes one type per expanded comparison."
clauses = ["temp.variadic", "temp.names"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int N> struct Tag {
  static constexpr int value = N;
};
template<class T> int visit();
template<int... Ns> int test() {
  int result[] = {visit<Tag<(Ns < 10)>...>()}; // cf-fail
  return result[0];
}
int main() { return test<2, 3, 19>(); }
