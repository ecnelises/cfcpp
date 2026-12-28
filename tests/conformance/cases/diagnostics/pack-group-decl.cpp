/* cf-test
purpose = "Apply ordinary call arity checks after expanding grouped expressions."
clauses = ["temp.variadic", "temp.names"]
mode = "diagnose"
code = "E.overload.none"
*/
int visit(int, int, int);
template<int... Ns> int test() {
  int result[] = {visit(40, (Ns < 10)...)}; // cf-fail
  return result[0];
}
int main() { return test<2, 3, 19>(); }
