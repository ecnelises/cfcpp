/* cf-test
purpose = "Report a missing trailing default at the current block declaration."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.param.default"
*/
void test() {
  void call(int, int);
  void call(int = 1, int); // cf-fail
}
