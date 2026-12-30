/* cf-test
purpose = "Hide an outer type alias with a fixed member enum."
clauses = ["dcl.enum", "dcl.typedef"]
mode = "run"
result = 42
*/
using E = int;
struct A {
  enum E : short;
};
enum A::E : short { v = 42 };
int main() { return A::v; }
