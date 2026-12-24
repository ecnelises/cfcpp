/* cf-test
purpose = "Preserve individual identities when reflecting a pack of concept arguments."
clauses = ["temp.arg.template", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T>
concept Four = sizeof(T) == 4;
template <class T>
concept One = sizeof(T) == 1;
template <template <class> concept... C> struct List {};
static_assert(template_arguments_of(^^List<Four, One>)[1] == ^^One);
int main() { return 42; }
