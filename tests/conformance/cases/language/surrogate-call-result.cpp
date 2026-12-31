/* cf-test
purpose = "Preserve the result category of an indirect call."
clauses = ["over.call.object", "expr.call", "dcl.ref"]
mode = "run"
result = 42
*/
int value = 40;
int &get() { return value; }
using Read = int &(*)();
struct Task { operator Read() const { return get; } };
int main() {
  Task{}() += 2;
  return value;
}
