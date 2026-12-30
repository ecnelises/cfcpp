/* cf-test
purpose = "Import completed enumerators with a using-enum declaration."
clauses = ["dcl.enum", "enum.udecl"]
mode = "run"
result = 42
*/
namespace N {
enum E : int { A = 40, B = ::N::A + 2 };
}
using enum N::E;
int main() { return B; }
