/* cf-test
purpose = "Reject a new attribute even when the definition comes first."
clauses = ["temp.deduct.call", "dcl.attr.indet"]
mode = "diagnose"
code = "E.attribute.indeterminate"
years = [26]
*/
template <class T> int f(T n) { return 42; }
template <class U> int f([[indeterminate]] U x); // cf-fail
