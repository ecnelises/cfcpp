/* cf-test
purpose = "Check a private return type in the friend context."
clauses = ["dcl.type.elab", "class.friend"]
mode = "run"
result = 42
*/
struct A {
private:
  enum E { v = 42 };
  friend E f(A);
};
enum A::E f(A) { return A::v; }
int main() { return int(f(A{})); }
