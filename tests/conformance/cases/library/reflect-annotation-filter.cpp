/* cf-test
purpose = "Ignore top-level const when filtering annotations by type"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
[[=42, =1.0, =23]] int x;
static_assert(annotations_of_with_type(^^x, ^^const int).size() == 2);
static_assert(extract<int>(annotations_of_with_type(^^x, ^^int)[1]) == 23);
int main() { return 42; }
