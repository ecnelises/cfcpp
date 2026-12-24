/* cf-test
purpose = "Find an annotation on a function declaration"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
[[=1]] void f();
static_assert(annotations_of(^^f).size() == 1);
int main() { return 42; }
