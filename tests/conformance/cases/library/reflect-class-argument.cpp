/* cf-test
purpose = "Class constants identify their template parameter objects"
clauses = ["meta.reflection.result", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <auto V> struct X {};
struct N {
  int x;
};
static_assert(template_arguments_of(^^X<N{42}>)[0] == reflect_constant(N{42}));
int main() { return 42; }
