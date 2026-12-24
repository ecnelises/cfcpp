/* cf-test
purpose = "Inspect the storage duration and cv-qualification of a variable"
clauses = ["meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto x = 42;
static_assert(type_of(^^x) == ^^const int);
static_assert(is_variable(^^x));
static_assert(has_static_storage_duration(^^x));
int main() { return 42; }
