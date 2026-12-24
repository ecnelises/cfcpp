/* cf-test
purpose = "Walk parents through namespace aliases"
clauses = ["meta.reflection.scope", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
namespace A {
int x;
}
namespace B = A;
static_assert(is_namespace_alias(^^B));
static_assert(dealias(^^B) == ^^A);
static_assert(parent_of(^^A::x) == ^^A);
static_assert(parent_of(^^A) == ^^::);
int main() { return 42; }
