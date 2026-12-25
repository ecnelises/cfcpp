/* cf-test
purpose = "A class template with a private base is not an aggregate and gets no aggregate deduction guide."
clauses = ["over.match.class.deduct", "dcl.init.aggr"]
mode = "diagnose"
code = "E.template.deduction"
*/
struct Base {
  int a;
};
template <class T> struct Bad : private Base {
  T x;
};
Bad b{{1}, 2}; // cf-fail
