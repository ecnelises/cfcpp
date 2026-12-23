/* cf-test
purpose = "A const_cast cannot target a function pointer."
clauses = ["expr.const.cast"]
mode = "diagnose"
code = "E.cast.const"
*/
void f();
auto p = const_cast<void (*)()>(&f); // cf-fail
