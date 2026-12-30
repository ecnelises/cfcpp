/* cf-test
purpose = "Select the underlying-type overload before completion and the enum overload afterwards."
clauses = ["dcl.enum", "over.match.best"]
mode = "run"
result = 42
*/
namespace N {
enum E : short;
constexpr int choose(short) { return 42; }
constexpr int choose(E) { return 1; }
enum E : short { A = 3, B = choose(N::A) };
} // namespace N
int main() { return N::B == 42 && N::choose(N::A) == 1 ? 42 : 0; }
