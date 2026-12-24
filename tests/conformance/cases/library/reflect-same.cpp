/* cf-test
purpose = "Type identity looks through aliases"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
using I = int;
static_assert(is_same_type(^^I, ^^int));
static_assert(is_void_type(^^void));
int main() { return 42; }
