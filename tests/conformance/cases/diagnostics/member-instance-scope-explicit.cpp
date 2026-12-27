/* cf-test
purpose = "An explicit instantiation of a member must appear in a namespace enclosing the class template."
clauses = ["temp.explicit", "temp.mem"]
mode = "diagnose"
code = "E.template.scope"
*/
namespace N {
template<class T> struct S {
  template<class U> int f(U n) { return n; }
};
}
namespace M {
template int N::S<int>::f<int>(int); // cf-fail
}
