/* cf-test
purpose = "Splice a reflected constant array"
clauses = ["meta.reflection.result"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr std::array a{12, 10, 20};
constexpr auto r = reflect_constant_array(a);
int main() { return [:r:][0] + [:r:][1] + [:r:][2]; }
