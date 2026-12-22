/* cf-test
purpose = "C++26 rejects usual arithmetic conversions between a floating type and an enumeration."
clauses = ["expr.arith.conv"]
mode = "diagnose"
code = "E.type.enum.arithmetic"
years = [26]
*/
enum A { a };
double f() { return 1.0 + a; } // cf-fail
