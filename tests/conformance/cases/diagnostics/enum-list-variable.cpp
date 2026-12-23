/* cf-test
purpose = "A nonconstant int narrows when initializing an enum with unsigned char base."
clauses = ["dcl.enum","dcl.init.list"]
mode = "diagnose"
code = "E.init.narrowing"
*/
enum class E : unsigned char {};
E make(int x) {
  return E{x}; // cf-fail
}
