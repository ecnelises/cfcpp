/* cf-test
purpose = "Diagnose an undeclared non-dependent object in a function template before any instantiation"
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int value(T) {
  return missing; // cf-fail
}
int missing = 42;
