/* cf-test
purpose = "Recover the primary template from a specialization"
clauses = ["meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct C {};
static_assert(is_class_template(^^C));
static_assert(has_template_arguments(^^C<int>));
static_assert(template_of(^^C<int>) == ^^C);
int main() { return 42; }
