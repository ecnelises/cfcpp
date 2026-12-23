/* cf-test
purpose = "Disallow floating-point reinterpretation through a scalar cast."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
auto x = reinterpret_cast<float>(42); // cf-fail
