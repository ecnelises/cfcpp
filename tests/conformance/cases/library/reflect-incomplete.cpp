/* cf-test
purpose = "Order incomplete types without instantiating definitions"
clauses = ["meta.reflection.traits", "compare.type"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X;
static_assert(is_class_type(^^X));
static_assert(type_order(^^X, ^^const X) != 0);
int main() { return 42; }
