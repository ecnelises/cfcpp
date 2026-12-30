/* cf-test
purpose = "Reach a published enumerator through a namespace alias."
clauses = ["basic.scope.pdecl", "namespace.alias"]
mode = "run"
result = 42
*/
namespace N {}
namespace Alias = N;
namespace N {
enum E : int { A = 40, B = Alias::A + 2 };
}
int main() { return N::B; }
