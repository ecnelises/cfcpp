/* cf-test
purpose = "Check an out-of-class return type in its member context."
clauses = ["dcl.type.elab", "class.access"]
mode = "run"
result = 42
*/
class A {
  enum E { v = 42 };

public:
  static E f();
};
enum A::E A::f() { return v; }
int main() { return int(A::f()); }
