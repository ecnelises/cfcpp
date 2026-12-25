/* cf-test
purpose = "A scoped enumeration is not a built-in pointer offset"
clauses = ["expr.add", "expr.sub"]
mode = "diagnose"
code = "E.type.binary"
*/
enum class Index { first };
int f(int* p) { return p[Index::first]; } // cf-fail
