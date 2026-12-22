/* cf-test
purpose = "An explicit constructor does not provide an implicit conversion from the argument type."
clauses = ["class.conv.ctor"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct X { explicit X(int); };
X bad = 1; // cf-fail
