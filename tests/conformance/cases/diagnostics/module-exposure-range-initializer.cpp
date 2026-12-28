/* cf-test
purpose = "A range initializer still names the TU-local object hidden in the loop body."
clauses = ["basic.link", "module.interface", "basic.scope.pdecl"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module exposure_range_initializer;
static int x = 42;
export template<class T> int value(T) {
  int rows[][1] = {{42}};
  for (int x : rows[x - 42]) // cf-fail
    return x;
  return 0;
}
