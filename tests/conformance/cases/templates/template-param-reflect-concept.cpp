/* cf-test
purpose = "Preserve the identity of a concept argument in reflection."
clauses = ["temp.arg.template", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C> consteval bool check() {
  return is_concept(^^C) && ^^C == ^^Four;
}
static_assert(check<Four>());
int main() { return 42; }
