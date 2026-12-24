/* cf-test
purpose = "Test an explicit constructor with an empty or nonempty range"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct T {
  explicit T(int);
};
static_assert(!is_constructible_type(^^T, {}));
static_assert(is_constructible_type(^^T, {^^int}));
int main() { return 42; }
