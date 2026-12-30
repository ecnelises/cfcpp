/* cf-test
purpose = "Allow separate fields of the same name in the enclosing and nested records."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
struct C {
  using A = struct {
    int x;
  };
  A v;
  int x;
};
int main() {
  C c{{40}, 2};
  return c.v.x + c.x;
}
