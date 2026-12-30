/* cf-test
purpose = "Reject a nonzero integer cast to the type of nullptr."
clauses = ["expr.reinterpret.cast", "conv.ptr"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
auto v = (decltype(nullptr))123; // cf-fail
int main() { return 42; }
