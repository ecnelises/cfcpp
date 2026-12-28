/* cf-test
purpose = "Keep a greater-than comparison inside a grouped member template pack expansion."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
struct Target {
  template<int... Ns> int visit() { return (Ns + ... + 40); }
};
template<class T, int... Ns> int test(T &x) {
  int result[] = {x.template visit<(10 > Ns)...>()};
  return result[0];
}
int main() {
  Target x;
  return test<Target, 2, 3, 19>(x);
}
