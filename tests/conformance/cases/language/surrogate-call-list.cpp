/* cf-test
purpose = "List-initialize an indirect parameter and allow a separate user-defined conversion."
clauses = ["over.call.object", "dcl.init.list"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
struct Task { operator Fn() const { return add; } };
struct Value { operator int() const { return 18; } };
int main() {
  Task t;
  return t({20}) + t(Value{});
}
