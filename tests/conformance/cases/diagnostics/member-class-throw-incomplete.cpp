/* cf-test
purpose = "Throwing a pointer to a nested class that was never defined remains ill-formed."
clauses = ["temp.inst", "except.throw"]
mode = "diagnose"
code = "E.throw.type"
*/
template<class T> struct Box { struct Item; };
using P = Box<int>::Item *;
void f(P p) {
  throw p; // cf-fail
}
