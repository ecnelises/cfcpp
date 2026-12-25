/* cf-test
purpose = "Catching a pointer to an incomplete nested class through an alias remains ill-formed."
clauses = ["temp.inst", "except.handle"]
mode = "diagnose"
code = "E.catch.type"
*/
template<class T> struct Box { struct Item; };
using P = Box<int>::Item *;
void f() {
  try { throw 1; }
  catch (P) {} // cf-fail
}
