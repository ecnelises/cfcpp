/* cf-test
purpose = "Recover defaulted constant template arguments"
clauses = ["meta.reflection.member.queries", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T, int N = 42> struct X {};
static_assert(template_arguments_of(^^X<char>)[0] == ^^char);
constexpr auto r = template_arguments_of(^^X<char>)[1];
int main() { return [:r:]; }
