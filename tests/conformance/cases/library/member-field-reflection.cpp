/* cf-test
purpose = "An extracted pointer and a spliced address can designate the first data member in constant evaluation."
clauses = ["meta.reflection.extract", "conv.mem", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
struct Pair { int x, y; };
using P = int Pair::*;
constexpr P first = std::meta::extract<P>(^^Pair::x);
constexpr P other = &[:^^Pair::y:];
constexpr Pair p{40, 2};
static_assert(first && other && first != other);
static_assert(p.*first + p.*other == 42);
int main() { return p.*first + p.*other; }
