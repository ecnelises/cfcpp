/* cf-test
purpose = "Diagnose an undeclared non-dependent identifier after local declarations in a multi-statement function template."
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> int compute(T x) {
  auto base = x;
  int offset = 1;
  return offset + missing; // cf-fail
}
int missing = 42;
