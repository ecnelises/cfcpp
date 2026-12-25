/* cf-test
purpose = "An unnamed namespace gives each named enumeration a distinct identity."
clauses = ["basic.def.odr", "dcl.enum"]
mode = "run"
result = 42
units = ["units/odr-enum-internal.cc"]
*/
namespace { enum Kind { id = 22 }; }
int peer();
int main() { return peer() + id; }
