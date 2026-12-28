/* cf-test
purpose = "Allow a decltype operand to refer to an introduced object."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
int i = 42;
}
using lib::i;
static_assert(^^decltype(i) == ^^int);
int main() { return i; }
