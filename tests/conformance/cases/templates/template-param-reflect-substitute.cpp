/* cf-test
purpose = "Form a specialization with reflected variable and concept templates."
clauses = ["temp.arg.template", "meta.reflection.substitute"]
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
static_assert(can_substitute(^^Select, {
                                           ^^value, ^^Four}));
static_assert(substitute(^^Select,
                         {
                             ^^value, ^^Four}) == ^^Select<value, Four>);
int main() { return 42; }
