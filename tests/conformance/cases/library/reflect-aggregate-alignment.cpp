/* cf-test
purpose = "Apply an explicit alignment to an injected member"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
consteval {
  define_aggregate(^^S,
                   {data_member_spec(^^char, {.name = "tag"}),
                    data_member_spec(^^int, {.name = "n", .alignment = 16})});
}
static_assert(sizeof(S) == 32);
static_assert(alignof(S) == 16);
static_assert(offset_of(^^S::n).bytes == 16);
int main() { return 42; }
