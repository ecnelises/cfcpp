/* cf-test
purpose = "Preserve annotation order across redeclarations"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
[[=2, =3]] void g();
void g[[=4]]();
static_assert(annotations_of(^^g).size() == 3);
static_assert([:constant_of(annotations_of(^^g)[0]):] == 2);
static_assert(extract<int>(annotations_of(^^g)[1]) == 3);
static_assert(extract<int>(annotations_of(^^g)[2]) == 4);
int main() { return 42; }
