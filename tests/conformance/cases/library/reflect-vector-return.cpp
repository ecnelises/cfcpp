/* cf-test
purpose = "Return and destroy a temporary vector of reflections"
clauses = ["expr.const.reflect", "vector"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
#include <vector>
consteval std::vector<info> f() { return {^^int, ^^double}; }
static_assert(f().size() == 2);
static_assert(f()[0] == ^^int);
int main() { return 42; }
