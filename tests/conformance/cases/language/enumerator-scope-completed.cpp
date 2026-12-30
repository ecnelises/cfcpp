/* cf-test
purpose = "Initialize a variable of the completed enum type from the injected name."
clauses = ["dcl.enum", "dcl.init"]
mode = "run"
result = 42
*/
namespace M {
enum E : int { A = 41, B = ::M::A + 1 };
constexpr E q = ::M::B;
} // namespace M
int main() { return M::q; }
