/* cf-test
purpose = "Canonicalize type arguments of alias specializations"
clauses = ["meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> using Ptr = T *;
using I = int;
static_assert(^^Ptr<int> == ^^Ptr<I>);
static_assert(template_of(^^Ptr<int>) == ^^Ptr);
static_assert(template_arguments_of(^^Ptr<I>)[0] == ^^int);
int main() { return 42; }
