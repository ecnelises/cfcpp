/* cf-test
purpose = "A nested argument expansion can be the right operand of an enclosing fold."
clauses = ["temp.variadic", "temp.names"]
mode = "run"
result = 42
*/
template<int... Ns> int visit() { return (Ns + ... + 16); }
template<int... Ns> int test() {
  int result[] = {(Ns + ... + visit<(Ns < 10)...>())};
  return result[0];
}
int main() { return test<2, 3, 19>(); }
