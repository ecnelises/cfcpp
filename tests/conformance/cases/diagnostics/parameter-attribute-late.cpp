/* cf-test
purpose = "Reject a new attribute on a function template definition."
clauses = ["temp.deduct.call", "dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
template <class T> int f(T n);
template <class U> int f(U x [[indeterminate]]) { return 42; } // cf-fail
