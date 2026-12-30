/* cf-test
purpose = "Name an unscoped enumeration as a return type."
clauses = ["dcl.type.elab", "dcl.enum"]
mode = "run"
result = 42
*/
struct A {
  enum E { v = 42 };
};
enum A::E read() { return A::v; }
int main() { return int(read()); }
