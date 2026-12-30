/* cf-test
purpose = "Resolve a scoped enumerator through its fully qualified enum type."
clauses = ["dcl.enum", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace M {
enum class E : int { x = 40, y = M::E::x + 2 };
}
int main() { return int(M::E::y); }
