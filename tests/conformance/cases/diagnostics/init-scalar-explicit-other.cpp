/* cf-test
purpose = "An explicit conversion to int cannot initialize a bool directly."
clauses = ["over.match.conv"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct X { explicit operator int() const; };
bool n(X{}); // cf-fail
