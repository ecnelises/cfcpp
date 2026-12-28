/* cf-test
purpose = "Copy initialization cannot use an explicit conversion even when adding only const."
clauses = ["over.match.conv", "class.conv.fct", "conv.qual"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct X { explicit operator int *(); };
const int *bad = X{}; // cf-fail
