/* cf-test
purpose = "Define a private enumeration in an enclosing namespace."
clauses = ["dcl.enum", "class.access"]
mode = "run"
result = 42
*/
class A {
  enum E : int;

public:
  static int f();
};
enum A::E : int { v = 42 };
int A::f() { return A::v; }
int main() { return A::f(); }
