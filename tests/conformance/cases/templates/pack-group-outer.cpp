/* cf-test
purpose = "Keep separately grouped shift and comparison operators in the same expanded argument."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
struct Target {
  template<int... Ns> int visit() { return (Ns + ... + 40); }
};
template<class T, int... Ns> int test(T &x) {
  int result[] = {x.template visit<((Ns >> 1) < 5)...>()};
  return result[0];
}
int main() {
  Target x;
  return test<Target, 2, 3, 19>(x);
}
