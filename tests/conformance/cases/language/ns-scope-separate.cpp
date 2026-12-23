/* cf-test
purpose = "Retain a using directive across namespace extensions"
clauses = ["namespace.def","namespace.udir"]
mode = "run"
result = 42
*/
namespace M {
int n = 42;
}
namespace A {
using namespace M;
}
namespace A {
int f() { return n; }
} // namespace A
int main() { return A::f(); }
