/* cf-test
purpose = "Extract and call a constexpr function pointer"
clauses = ["meta.reflection.extract"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr int f(int n) { return n + 1; }
constexpr auto p = extract<int (*)(int)>(^^f);
static_assert(p(41) == 42);
int main() { return p(41); }
