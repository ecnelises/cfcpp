/* cf-test
purpose = "A function handler cannot find automatic variables declared inside the protected body"
clauses = ["except.handle", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.name"
*/
int f() try {
  int n = 42;
  throw 1;
} catch (...) {
  return n; // cf-fail
}
