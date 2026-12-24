/* cf-test
purpose = "Deduce the return type of a substituted function"
clauses = ["meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> constexpr auto answer() { return T(42); }
constexpr auto r = substitute(^^answer, {^^int});
int main() { return [:r:](); }
