/* cf-test
purpose = "Bind the outer name in the initializer and the new inner name afterwards."
clauses = ["basic.scope.pdecl", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace N {
constexpr int A = 40;
namespace Q {
enum E : int { A = N::A, B = Q::A + 2 };
}
} // namespace N
int main() { return N::Q::B; }
