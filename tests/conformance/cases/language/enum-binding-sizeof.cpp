/* cf-test
purpose = "Use the fixed underlying size in an unevaluated type operand."
clauses = ["dcl.type.elab", "expr.sizeof"]
mode = "run"
result = 42
*/
struct A {
  enum E : unsigned short { v = 40 };
};
int main() { return A::v + sizeof(enum A::E); }
