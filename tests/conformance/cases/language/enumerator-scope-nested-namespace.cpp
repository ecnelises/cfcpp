/* cf-test
purpose = "Resolve a nested namespace before looking up an earlier enumerator."
clauses = ["basic.scope.pdecl", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
namespace Inner {
enum E : int { A = 40, B = N::Inner::A + 2 };
}
} // namespace N
int main() { return N::Inner::B; }
