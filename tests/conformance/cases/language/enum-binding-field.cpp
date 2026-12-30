/* cf-test
purpose = "Declare and initialize an elaborated enumeration member."
clauses = ["dcl.type.elab", "class.base.init"]
mode = "run"
result = 42
*/
struct A {
  enum E { v = 42 };
};
struct B {
  enum A::E e;
  B() : e(A::v) {}
};
int main() { return B{}.e; }
