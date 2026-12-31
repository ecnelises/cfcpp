/* cf-test
purpose = "A conversion from a shared virtual base supplies a single candidate."
clauses = ["over.call.object", "class.mi"]
mode = "run"
result = 42
*/
using Fn = int (*)(int);
int add(int x) { return x + 2; }
struct Base { operator Fn() const { return add; } };
struct Left : virtual Base {};
struct Right : virtual Base {};
struct Task : Left, Right {};
int main() { return Task{}(40); }
