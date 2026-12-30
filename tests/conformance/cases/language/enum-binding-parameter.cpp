/* cf-test
purpose = "Accept a qualified enum in a parameter with a default argument."
clauses = ["dcl.type.elab", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct A {
  enum E { v = 42 };
};
int f(enum A::E e = A::v) { return int(e); }
int main() { return f(); }
