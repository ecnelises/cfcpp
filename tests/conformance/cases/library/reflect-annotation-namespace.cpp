/* cf-test
purpose = "Recover an annotation on a namespace definition"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
namespace[[=42]] demo {}
static_assert(extract<int>(annotations_of(^^demo)[0]) == 42);
int main() { return 42; }
