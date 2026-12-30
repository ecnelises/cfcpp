/* cf-test
purpose = "A virtual base does not exempt a constexpr object from the literal type requirement."
clauses = ["basic.types", "dcl.constexpr", "class.dtor", "class.mi"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X { int n = 42; };
struct Y : virtual X { ~Y() {} };
constexpr Y value{}; // cf-fail
int main() { return value.n; }
