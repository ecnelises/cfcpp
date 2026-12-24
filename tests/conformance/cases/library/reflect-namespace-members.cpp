/* cf-test
purpose = "Include declarations of different kinds in a namespace"
clauses = ["meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
namespace X {
int a;
void f();
using Int = int;
struct Y {};
} // namespace X
static_assert(members_of(^^X, access_context::current()).size() == 4);
int main() { return 42; }
