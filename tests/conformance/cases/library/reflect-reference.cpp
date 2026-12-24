/* cf-test
purpose = "A reference and its referent designate the same object"
clauses = ["meta.reflection.result", "expr.prim.splice"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
int x = 42;
int &y = x;
static_assert(object_of(^^x) == object_of(^^y));
static_assert(reflect_object(x) == object_of(^^x));
int main() { return [:object_of(^^y):]; }
