/* cf-test
purpose = "Qualify through the global namespace inside a namespace definition."
clauses = ["basic.scope.pdecl", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
enum E : int { A = 40, B = ::N::A + 2 };
}
int main() { return N::B; }
