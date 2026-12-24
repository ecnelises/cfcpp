/* cf-test
purpose = "Splice a variable template specialization"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> constexpr T number = 42;
static_assert(substitute(^^number, {^^int}) == ^^number<int>);
int main() { return [:^^number<int>:]; }
