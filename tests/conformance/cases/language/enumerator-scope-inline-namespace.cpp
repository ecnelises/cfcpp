/* cf-test
purpose = "Find an earlier enumerator in an inline namespace through its parent."
clauses = ["basic.scope.pdecl", "namespace.def"]
mode = "run"
result = 42
*/
namespace N {
inline namespace V {
enum E : int { A = 40, B = N::A + 2 };
}
} // namespace N
int main() { return N::B; }
