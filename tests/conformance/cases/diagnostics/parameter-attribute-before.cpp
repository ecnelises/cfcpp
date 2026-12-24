/* cf-test
purpose = "Reject the C++26 attribute on an uninstantiated template in earlier modes."
clauses = ["temp.deduct.call", "dcl.attr.grammar"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
template <class T> int f([[indeterminate]] T x) { return x; } // cf-fail
