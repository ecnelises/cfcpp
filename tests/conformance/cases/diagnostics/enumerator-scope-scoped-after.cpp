/* cf-test
purpose = "Keep enumerators of a scoped enum within its own scope after completion."
clauses = ["dcl.enum", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace A {
enum class E : int { x = 40, y = E::x + 2 };
}
int main() { return A::y; } // cf-fail
