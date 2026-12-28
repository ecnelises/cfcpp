/* cf-test
purpose = "Check explicit template argument arity after expanding a grouped comparison."
clauses = ["temp.variadic", "temp.names"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Target {
  template<int N> int visit() { return N; }
};
template<class T, int... Ns> int test(T &x) {
  int result[] = {x.template visit<(Ns < 10)...>()}; // cf-fail
  return result[0];
}
int main() {
  Target x;
  return test<Target, 2, 3, 19>(x);
}
