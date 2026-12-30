/* cf-test
purpose = "Use an enumerated return type from a different class."
clauses = ["dcl.type.elab", "class.mem"]
mode = "run"
result = 42
*/
struct A {
  enum E { v = 42 };
};
struct B {
  static enum A::E read() { return A::v; }
};
int main() { return int(B::read()); }
