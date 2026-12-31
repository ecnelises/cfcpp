/* cf-test
purpose = "An ordinary call can select a conversion to a function pointer."
clauses = ["over.call.object", "expr.call"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
struct Task { operator Fn() const { return add; } };
int main() { return Task{}(40); }
