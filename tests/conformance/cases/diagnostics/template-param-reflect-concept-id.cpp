/* cf-test
purpose = "Reject reflection of the result of applying a concept parameter."
clauses = ["temp.arg.template", "expr.reflect"]
mode = "diagnose"
code = "E.reflect.name"
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C> consteval auto f() { return ^^C<int>; } // cf-fail
constexpr auto bad = f<Four>();
int main() { return 42; }
