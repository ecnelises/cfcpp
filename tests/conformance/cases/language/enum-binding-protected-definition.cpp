/* cf-test
purpose = "Preserve the declared access on an out-of-class definition."
clauses = ["dcl.enum", "class.access.base"]
mode = "run"
result = 42
*/
struct A {
protected:
  enum E : int;
};
enum A::E : int { v = 42 };
struct B : A {
  static int f() { return v; }
};
int main() { return B::f(); }
