/* cf-test
purpose = "Use a complete opaque enum before any enumerators are defined."
clauses = ["dcl.enum", "expr.sizeof"]
mode = "run"
result = 42
*/
struct A {
  enum E : unsigned;
};
int size(enum A::E x) { return sizeof(x); }
int main() { return size(static_cast<A::E>(1)) + 38; }
