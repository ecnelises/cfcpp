/* cf-test
purpose = "Reject a conflicting thread-local specifier."
clauses = ["temp.expl.spec", "basic.stc.thread"]
mode = "diagnose"
code = "E.decl.thread"
*/
template<class T> struct A {
  static int n;
  static int m;
};
using X = A<int>;
template<> thread_local int X::n = 42; // cf-fail
int main() { return X::n; }
