/* cf-test
purpose = "An explicit specialization cannot follow an explicit instantiation of that member."
clauses = ["temp.explicit", "temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S {
  template<class T> int f(T n) { return n; }
};
extern template int S::f<int>(int);
template<> int S::f(int) { return 1; } // cf-fail
