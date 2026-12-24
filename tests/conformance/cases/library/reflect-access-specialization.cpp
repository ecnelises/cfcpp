/* cf-test
purpose = "Instantiate a designating class template specialization"
clauses = ["meta.reflection.access.context", "meta.reflection.access.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct A {
  int x;
};
constexpr auto t = access_context::unprivileged().via(^^A<int>);
static_assert(is_accessible(^^A<int>::x, t));
int main() { return 42; }
