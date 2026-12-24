/* cf-test
purpose = "Inspect the element types of a tuple"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
#include <tuple>
using T = std::tuple<int, long>;
static_assert(tuple_size(^^T) == 2);
static_assert(tuple_element(1, ^^T) == ^^long);
int main() { return 42; }
