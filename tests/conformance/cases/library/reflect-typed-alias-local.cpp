/* cf-test
purpose = "Disjoint local declarations with the same spelling bind to distinct alias targets."
clauses = ["meta.reflection.substitute", "temp.alias", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> using Ptr = T *;
consteval bool check() {
  info first;
  {
    struct X {};
    first = substitute(^^Ptr, {^^X});
    if (dealias(first) != ^^X *) return false;
  }
  struct X {};
  auto second = substitute(^^Ptr, {^^X});
  return first != second && dealias(second) == ^^X *;
}
static_assert(check());
int main() { return 42; }
