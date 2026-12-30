/* cf-test
purpose = "Hide a name in an outer namespace during a later initializer."
clauses = ["basic.scope.pdecl", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
int A = 1;
namespace V {
enum E : int { A = 40, B = V::A + 2, C = N::V::B };
}
} // namespace N
int main() { return N::V::C; }
