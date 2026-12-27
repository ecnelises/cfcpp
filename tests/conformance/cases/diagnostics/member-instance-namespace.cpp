/* cf-test
purpose = "An explicit specialization of a member template cannot appear in an unrelated namespace."
clauses = ["temp.expl.spec", "dcl.meaning"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace N {
struct S {
  template<class T> int f(T n) { return n; }
};
}
namespace M {
template<> int N::S::f(int) { return 1; } // cf-fail
}
