/* cf-test
purpose = "Splice the underlying constant of a class annotation"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct[[=42]] C {};
constexpr auto a = annotations_of(^^C)[0];
static_assert(is_annotation(a));
static_assert(type_of(a) == ^^int);
int main() { return [:constant_of(a):]; }
