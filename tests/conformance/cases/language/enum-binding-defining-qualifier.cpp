/* cf-test
purpose = "Use the original class via a type alias in the qualifier."
clauses = ["dcl.enum", "dcl.typedef"]
mode = "run"
result = 42
*/
struct A {
  enum E : int;
};
using X = A;
enum X::E : int { v = 42 };
int main() { return A::v; }
