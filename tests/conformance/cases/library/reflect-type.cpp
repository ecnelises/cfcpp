/* cf-test
purpose = "Recognize types and namespaces"
clauses = ["meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
static_assert(is_type(^^int));
static_assert(!is_type(^^::));
static_assert(is_namespace(^^std::meta));
int main() { return 42; }
