/* cf-test
purpose = "Track attributes independently for each parameter."
clauses = ["temp.deduct.call", "dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
template <class T> int f(T n [[indeterminate]], int i);
template <class U> int f(U x, int j [[indeterminate]]) { return x; } // cf-fail
