/* cf-test
purpose = "Enumerate scoped constants in declaration order"
clauses = ["meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
enum class Color { red, green, blue };
static_assert(enumerators_of(^^Color).size() == 3);
static_assert(enumerators_of(^^Color)[1] == ^^Color::green);
int main() { return 42; }
