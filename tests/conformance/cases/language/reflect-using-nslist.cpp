/* cf-test
purpose = "Omit foreign entities introduced by using-declarations from namespace members."
clauses = ["expr.reflect", "namespace.udecl", "meta.reflection.member.queries"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
struct T {};
using I = int;
template<class X> struct Box {};
int f();
int x;
} // namespace lib
namespace api {
using lib::T, lib::I, lib::Box, lib::f, lib::x;
int y = 42;
} // namespace api
static_assert(members_of(^^api, access_context::unchecked()).size() == 1);
int main() { return api::y; }
