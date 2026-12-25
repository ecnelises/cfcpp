/* cf-test
purpose = "Diagnose an undeclared non-dependent literal call before a later declaration or instantiation"
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f() {
  return missing(42, true); // cf-fail
}
int missing(int, bool);
