/* cf-test
purpose = "Query the current namespace outside a class or function"
clauses = ["meta.reflection.scope"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
static_assert(current_namespace() == ^^::);
static_assert(current_function() == info{});
static_assert(current_class() == info{});
int main() { return 42; }
