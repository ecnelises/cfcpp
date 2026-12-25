/* cf-test
purpose = "An opaque enumeration declaration does not provide an enumerator definition."
clauses = ["basic.def.odr", "dcl.enum"]
mode = "run"
result = 42
units = ["units/odr-enum-opaque.cc"]
*/
enum class Color { red = 21 };
int peer();
int main() { return peer() + int(Color::red); }
