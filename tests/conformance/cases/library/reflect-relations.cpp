/* cf-test
purpose = "Test conversion, assignment and swappability"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
static_assert(is_convertible_type(^^int, ^^short));
static_assert(!is_assignable_type(^^int, ^^int));
static_assert(is_swappable_type(^^int));
int main() { return 42; }
