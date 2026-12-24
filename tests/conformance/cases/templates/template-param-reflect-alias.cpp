/* cf-test
purpose = "Reflect aliases through a template parameter with an inner default."
clauses = ["temp.arg.template", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> using Ptr = T *;
template <template <class = char> class A> consteval bool check() {
  return template_of(^^A<>) == ^^Ptr &&template_arguments_of(^^A<>)[0] ==
         ^^char;
}
static_assert(check<Ptr>());
int main() { return 42; }
