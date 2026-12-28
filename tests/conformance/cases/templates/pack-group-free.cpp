/* cf-test
purpose = "Bound the expansion inside an explicit function template argument list."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<int... Ns> int visit() { return (Ns + ... + 40); }
template<int... Ns> int test() {
  int result[] = {visit<(Ns > 10 ? 0 : 1)...>()};
  return result[0];
}
int main() { return test<2, 3, 19>(); }
