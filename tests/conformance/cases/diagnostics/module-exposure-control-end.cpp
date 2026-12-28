/* cf-test
purpose = "Restore lookup of a TU-local name at the end of a selection statement."
clauses = ["basic.link", "module.interface", "basic.scope.pdecl"]
mode = "diagnose"
code = "E.module.exposure"
*/
export module exposure_control_end;
static int x = 42;
export template<class T> int value(T) {
  if (int x = 0; x)
    return x;
  else
    (void)x;
  return x; // cf-fail
}
