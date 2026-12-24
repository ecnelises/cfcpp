/* cf-test
purpose = "Recover a canonical type from its alias"
clauses = ["meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {};
using Y = X;
static_assert(is_type_alias(^^Y));
static_assert(is_type(^^Y));
static_assert(^^Y != ^^X);
static_assert(dealias(^^Y) == ^^X);
int main() { return 42; }
