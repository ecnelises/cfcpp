/* cf-test
purpose = "Diagnose an undeclared unqualified call whose arguments are strictly non-dependent at definition time."
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> int compute(int x) {
  return missing(x + 1); // cf-fail
}
int missing(int);
