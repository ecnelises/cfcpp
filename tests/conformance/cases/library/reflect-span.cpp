/* cf-test
purpose = "View a static sequence of reflection values"
clauses = ["expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
#include <span>
constexpr info xs[] = {^^int, ^^double};
static_assert(std::span(xs).size() == 2);
int main() { return 42; }
