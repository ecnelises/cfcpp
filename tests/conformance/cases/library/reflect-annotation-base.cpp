/* cf-test
purpose = "Query the annotation of a direct base relationship"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct B {};
struct D : [[=42]] B {};
constexpr auto b = bases_of(^^D, access_context::current())[0];
static_assert(extract<int>(annotations_of(b)[0]) == 42);
int main() { return 42; }
