/* cf-test
purpose = "Exclude a grouped less-than comparison from the delimiters of a member template argument."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
struct Target {
  template<int... Ns> int visit() { return (Ns + ... + 40); }
};
template<class T, int... Ns> int test(T &x) {
  int result[] = {x.template visit<(Ns < 10)...>()};
  return result[0];
}
int main() {
  Target x;
  return test<Target, 2, 3, 19>(x);
}
