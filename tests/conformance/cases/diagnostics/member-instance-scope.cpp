/* cf-test
purpose = "A class template qualifier cannot place a member template specialization in an unrelated namespace."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace N {
template<class T> struct S {
  template<class U> int f(U n) { return n; }
};
}
namespace M {
template<> template<> int N::S<int>::f<int>(int n) { return n; } // cf-fail
}
