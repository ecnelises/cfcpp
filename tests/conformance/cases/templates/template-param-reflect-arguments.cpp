/* cf-test
purpose = "Recover variable and concept template arguments in parameter order."
clauses = ["temp.arg.template", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> constexpr int value = sizeof(T);
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> auto V, template <class> concept C> struct Select {};
static_assert(template_arguments_of(^^Select<value, Four>)[0] == ^^value);
static_assert(template_arguments_of(^^Select<value, Four>)[1] == ^^Four);
int main() { return 42; }
