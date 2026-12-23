/* cf-test
purpose = "Reopen a namespace containing an unnamed namespace"
clauses = ["namespace.def","namespace.udir"]
mode = "run"
result = 42
*/
namespace A {
namespace {
int n = 42;
}
} // namespace A
namespace A {
int f() { return n; }
} // namespace A
int main() { return A::f(); }
