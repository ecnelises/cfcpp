/* cf-test
purpose = "An unscoped enumeration on the left cannot subtract a pointer"
clauses = ["expr.add"]
mode = "diagnose"
code = "E.type.binary"
*/
enum Index { first };
int f(int* p) { return first - p; } // cf-fail
