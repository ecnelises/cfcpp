/* cf-test
purpose = "Preserve thread storage duration in the specialization."
clauses = ["temp.expl.spec", "basic.stc.thread"]
mode = "diagnose"
code = "E.decl.thread"
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
  static thread_local int n;
};
using X = A<int>;
template<> int X::n = 42; // cf-fail
int main() { return 42; }
