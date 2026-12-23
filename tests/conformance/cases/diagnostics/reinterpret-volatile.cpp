/* cf-test
purpose = "Disallow removing volatility through a reference reinterpretation."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
volatile int n;
auto &x = reinterpret_cast<unsigned &>(n); // cf-fail
