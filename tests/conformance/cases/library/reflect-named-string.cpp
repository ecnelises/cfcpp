/* cf-test
purpose = "Keep the trailing null of a named character array"
clauses = ["meta.reflection.result"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr char x[] = "42";
static_assert(size_of(type_of(reflect_constant_string(x))) == 4);
int main() { return 42; }
