/* cf-test
purpose = "Reject a reflected template argument of the wrong kind."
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
static_assert(!can_substitute(^^Select, {
                                            ^^Four, ^^value}));
static_assert(!can_substitute(^^Select, {
                                            ^^value, ^^value}));
int main() { return 42; }
