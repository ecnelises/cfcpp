/* cf-test
purpose = "Construct an object with a virtual base during constant evaluation starting in C++26."
clauses = ["basic.types", "dcl.constexpr", "expr.const", "class.mi"]
mode = "diagnose"
[cxx20]
code = "E.constexpr"
[cxx23]
code = "E.constexpr"
[cxx26]
mode = "run"
result = 42
*/
struct X {};
struct Y : virtual X {};
constexpr Y v{}; // cf-fail
int main() { return static_cast<const X *>(&v) ? 42 : 1; }
