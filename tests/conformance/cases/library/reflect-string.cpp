/* cf-test
purpose = "Splice a reflected constant string"
clauses = ["meta.reflection.result"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto r = reflect_constant_string("abc");
static_assert(size_of(type_of(r)) == 4);
static_assert([:r:][1] == 'b');
int main() { return 42; }
