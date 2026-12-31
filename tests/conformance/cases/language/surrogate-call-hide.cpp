/* cf-test
purpose = "The most derived conversion hides a base conversion to the same type."
clauses = ["over.call.object", "class.conv.fct"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
int other(int) { return 0; }
struct Base { operator Fn() const { return other; } };
struct Task : Base { operator Fn() const { return add; } };
int main() { return Task{}(40); }
