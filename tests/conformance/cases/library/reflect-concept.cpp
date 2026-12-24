/* cf-test
purpose = "Concepts are templates distinct from variable templates"
clauses = ["meta.reflection.queries", "meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T>
concept Big = sizeof(T) > 1;
static_assert(is_template(^^Big));
static_assert(is_concept(^^Big));
static_assert(!is_variable_template(^^Big));
static_assert(can_substitute(^^Big, {^^int}));
int main() { return 42; }
