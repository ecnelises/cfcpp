/* cf-test
purpose = "A declaration appearing only after a template definition cannot supply ADL for fixed argument types."
clauses = ["temp.dep.candidate", "temp.dep.expr", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N { struct X {}; }
template<class T> int call(N::X x, T t) {
  return missing(x, static_cast<int>(t)); // cf-fail
}
namespace N { int missing(X, int) { return 1; } }
int main() { return call({}, 0); }
