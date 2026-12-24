/* cf-test
purpose = "Query the rank and extent of a multidimensional array"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
static_assert(rank(^^int[2][3]) == 2);
static_assert(extent(^^int[2][3], 1) == 3);
int main() { return 42; }
