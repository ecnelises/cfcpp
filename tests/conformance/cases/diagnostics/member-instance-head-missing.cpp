/* cf-test
purpose = "Specializing a member template of two enclosing class templates requires three specialization heads."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct A {
  template<class U> struct B {
    template<class V> int f(V n) { return n; }
  };
};
template<> template<> int A<int>::B<long>::f<int>(int n) { return n; } // cf-fail
