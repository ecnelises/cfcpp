/* cf-test
purpose = "Each of two argument expansions in one template-id has independent delimiters."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<int... Ns> int visit() { return (Ns + ... + 0); }
template<int... Ns> int test() {
  int result[] = {visit<(Ns < 10)..., 38, (Ns >> 3)...>()};
  return result[0];
}
int main() { return test<2, 3, 19>(); }
