/* cf-test
purpose = "Call through a conversion to a function reference."
clauses = ["over.call.object", "dcl.ref"]
mode = "run"
result = 42
*/
using Fn = int (&)(int);
int add(int x) { return x + 2; }
struct Task { operator Fn() const { return add; } };
int main() { return Task{}(40); }
