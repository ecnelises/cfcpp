/* cf-test
purpose = "A condition variable does not hide an explicitly global TU-local reference."
clauses = ["basic.link", "module.interface", "basic.scope.pdecl"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module exposure_control_global;
static int x = 42;
export template<class T> int value(T) {
  if (int x = 1; x)
    return ::x; // cf-fail
  return 0;
}
