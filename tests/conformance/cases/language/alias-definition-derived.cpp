/* cf-test
purpose = "Parse a base clause before the class body."
clauses = ["dcl.typedef", "class.derived"]
mode = "run"
result = 42
*/
struct Base {
  int x;
};
using A = struct D : Base {
  int y;
};
int main() {
  A a{{40}, 2};
  return a.x + a.y;
}
