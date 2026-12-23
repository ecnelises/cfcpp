/* cf-test
purpose = "Reject a reinterpret_cast between different integer types."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
auto x = reinterpret_cast<unsigned>(42); // cf-fail
