/* cf-test
purpose = "An undeclared non-dependent namespace object cannot be introduced by a subsequent declaration"
clauses = ["temp.res", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> int f() {
  return missing; // cf-fail
}
int missing = 42;
int main() { return f<void>(); }
