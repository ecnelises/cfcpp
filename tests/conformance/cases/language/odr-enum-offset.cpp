/* cf-test
purpose = "An anonymous enum preceding a shared class does not change the class's definition."
clauses = ["basic.def.odr", "dcl.enum"]
mode = "run"
result = 42
units = ["units/odr-enum-offset.cc"]
*/
struct X { enum { value = 21 }; };
int peer();
int main() { return peer() + X::value; }
