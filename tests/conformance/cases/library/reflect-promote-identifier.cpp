/* cf-test
purpose = "A promoted identifier can supply a constant pointer argument"
clauses = ["meta.define.static", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {};
template <const char *> struct A {};
constexpr auto sv = identifier_of(^^S);
using T = A<std::define_static_string(sv)>;
static_assert(sv[0] == 'S');
static_assert(sizeof(T) > 0);
int main() { return 42; }
