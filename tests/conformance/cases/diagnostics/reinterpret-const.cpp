/* cf-test
purpose = "Do not cast away const when the ultimate pointee type changes."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
const int *p;
auto x = reinterpret_cast<unsigned *>(p); // cf-fail
