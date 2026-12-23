/* cf-test
purpose = "Look up names in the declaring namespace of an out of line function definition"
clauses = ["namespace.def","namespace.udir"]
mode = "run"
result = 42
*/
namespace A {
int n = 42;
}
namespace B {
using namespace A;
int f();
} // namespace B
int B::f() { return n; }
int main() { return B::f(); }
