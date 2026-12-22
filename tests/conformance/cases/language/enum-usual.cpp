/* cf-test
purpose = "C++26 rejects usual arithmetic conversions between different enumeration types."
clauses = ["expr.arith.conv"]
mode = "diagnose"
code = "E.type.enum.arithmetic"
years = [26]
*/
enum A { a };
enum B { b };
int f() { return a + b; } // cf-fail
