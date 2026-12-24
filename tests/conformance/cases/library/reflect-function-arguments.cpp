/* cf-test
purpose = "Recover a function template and its arguments"
clauses = ["meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> constexpr T inc(T a) { return a + 1; }
static_assert(template_of(^^inc<int>) == ^^inc);
static_assert(template_arguments_of(^^inc<long>)[0] == ^^long);
int main() { return 42; }
