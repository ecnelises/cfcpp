/* cf-test
purpose = "An array bound in an expanded argument may contain a relational comparison."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<int... Ns> int visit() { return (Ns + ... + 26); }
template<int... Ns> int test() {
  int result[] = {visit<sizeof(int[Ns < 10 ? 1 : 2])...>()};
  return result[0];
}
int main() { return test<2, 3, 19>(); }
