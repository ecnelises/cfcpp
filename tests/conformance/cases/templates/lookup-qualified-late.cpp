/* cf-test
purpose = "A namespace-qualified call cannot find a later declaration even in an associated namespace"
clauses = ["temp.res", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N {
struct X {};
}
template <class T> int run(T x) {
  return N::pick(x); // cf-fail
}
namespace N {
int pick(X) { return 42; }
}
int main() { return run(N::X{}); }
