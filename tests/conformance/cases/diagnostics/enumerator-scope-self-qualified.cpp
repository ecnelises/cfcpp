/* cf-test
purpose = "Exclude the new enumerator from its own qualified initializer."
clauses = ["basic.scope.pdecl", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace A {
constexpr int x = 40;
namespace B {
enum { x = B::x + 2 }; // cf-fail
}
} // namespace A
int main() { return A::B::x; }
