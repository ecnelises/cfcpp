/* cf-test
purpose = "Equal annotation values can have distinct occurrences"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
[[=1, =1]] int x;
static_assert(annotations_of(^^x)[0] != annotations_of(^^x)[1]);
static_assert(constant_of(annotations_of(^^x)[0]) == reflect_constant(1));
int main() { return 42; }
