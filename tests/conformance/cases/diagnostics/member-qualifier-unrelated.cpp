/* cf-test
purpose = "Diagnose selection of a template specialization outside the object hierarchy."
clauses = ["expr.ref", "class.access.base"]
mode = "diagnose"
code = "E.class.conversion"
*/
template <class T> struct Base {
  int n;
};
struct Child : Base<int> {};
int f(Child &c) { return c.Base<double>::n; } // cf-fail
