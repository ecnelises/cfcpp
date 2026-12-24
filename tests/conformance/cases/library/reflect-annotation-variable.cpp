/* cf-test
purpose = "Use a template argument inside a variable annotation"
clauses = ["meta.reflection.annotation", "dcl.attr.annotation"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <int N> int value[[=N]];
static_assert(extract<int>(annotations_of(^^value<42>)[0]) == 42);
int main() { return 42; }
