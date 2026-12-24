/* cf-test
purpose = "Recover a variable template and its arguments"
clauses = ["meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> constexpr int number = 42;
static_assert(template_of(^^number<char>) == ^^number);
static_assert(template_arguments_of(^^number<int>)[0] == ^^int);
int main() { return 42; }
