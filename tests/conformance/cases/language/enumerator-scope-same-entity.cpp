/* cf-test
purpose = "Designate the same entity through both qualified spellings after completion."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
namespace N {
enum E : int { A = 40, B = 2 + static_cast<int>(N::A) };
}
static_assert(N::A == N::E::A);
int main() { return N::B; }
