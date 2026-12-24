/* cf-test
purpose = "Extract and splice a reflected integer constant"
clauses = ["meta.reflection.result", "meta.reflection.extract"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto r = reflect_constant(42);
static_assert(is_value(r));
static_assert(type_of(r) == ^^int);
static_assert(extract<int>(r) == 42);
int main() { return [:r:]; }
