/* cf-test
purpose = "A reference reinterpretation needs a glvalue."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
auto &&x = reinterpret_cast<const int &&>(42); // cf-fail
