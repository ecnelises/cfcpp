/* cf-test
purpose = "Refer separately to a namespace variable and a scoped enumerator with the same name."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
namespace N {
constexpr int A = 40;
enum class E : int { A = 2, B = ::N::A + A };
} // namespace N
int main() { return int(N::E::B); }
