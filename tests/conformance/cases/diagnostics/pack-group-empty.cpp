/* cf-test
purpose = "An empty comparison expansion preserves a fixed argument and cannot supply a second one."
clauses = ["temp.variadic", "temp.names"]
mode = "diagnose"
code = "E.overload.none"
*/
template<int N, int M> int visit() { return N + M; }
template<int... Ns> int test() {
  int result[] = {visit<42, (Ns < 10)...>()}; // cf-fail
  return result[0];
}
int main() { return test<>(); }
