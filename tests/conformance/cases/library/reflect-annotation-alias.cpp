/* cf-test
purpose = "An annotation applies to the type alias itself"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
using I[[=42]] = int;
static_assert(extract<int>(annotations_of(^^I)[0]) == 42);
int main() { return 42; }
