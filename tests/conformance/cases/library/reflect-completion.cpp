/* cf-test
purpose = "Observe completion at the evaluation point"
clauses = ["meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S;
static_assert(!is_complete_type(^^S));
struct S {};
static_assert(is_complete_type(^^S));
int main() { return 42; }
