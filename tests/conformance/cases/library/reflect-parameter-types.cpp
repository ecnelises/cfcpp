/* cf-test
purpose = "A function type supplies parameter types"
clauses = ["meta.reflection.queries", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
using F = int(char, long);
static_assert(parameters_of(^^F)[1] == ^^long);
static_assert(return_type_of(^^F) == ^^int);
int main() { return 42; }
