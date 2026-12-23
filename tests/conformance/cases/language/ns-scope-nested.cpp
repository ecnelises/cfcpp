/* cf-test
purpose = "Resolve a sibling namespace from a nested alias"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace A::B {
int n = 42;
}
namespace A::C {
namespace D = B;
int f() { return D::n; }
} // namespace A::C
int main() { return A::C::f(); }
