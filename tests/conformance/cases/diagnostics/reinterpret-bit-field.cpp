/* cf-test
purpose = "A bit-field has no address for reference reinterpretation."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
struct A { unsigned n : 6; } a;
auto &x = reinterpret_cast<unsigned &>(a.n); // cf-fail
