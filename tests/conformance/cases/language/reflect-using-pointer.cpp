/* cf-test
purpose = "Form a pointer type even when its pointee is named by a using-declaration."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
struct T {};
} // namespace lib
using lib::T;
static_assert(^^T * == ^^lib::T *);
int main() { return 42; }
