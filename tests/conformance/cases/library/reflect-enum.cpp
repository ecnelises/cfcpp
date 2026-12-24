/* cf-test
purpose = "Identify the name and type of a scoped enumerator"
clauses = ["meta.reflection.queries", "meta.reflection.names"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
enum class Fruit { pear = 42 };
static_assert(is_enumerator(^^Fruit::pear));
static_assert(type_of(^^Fruit::pear) == ^^Fruit);
static_assert(identifier_of(^^Fruit::pear) == "pear");
int main() { return 42; }
