/* cf-test
purpose = "A local array is odr-used when its address escapes a default argument."
clauses = ["dcl.fct.default", "basic.def.odr", "basic.pre"]
mode = "diagnose"
code = "E.default.local"
*/
int main() {
  constexpr int x[] = {42};
  int read(const int *p = x); // cf-fail
  return 42;
}
