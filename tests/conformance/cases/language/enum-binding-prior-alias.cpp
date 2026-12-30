/* cf-test
purpose = "Keep a previously formed alias bound to the completed enum."
clauses = ["dcl.enum", "dcl.typedef"]
mode = "run"
result = 42
*/
namespace A {
enum E : int;
}
using Type = enum A::E;
enum A::E : int { v = 42 };
int main() {
  Type t = A::v;
  return t;
}
