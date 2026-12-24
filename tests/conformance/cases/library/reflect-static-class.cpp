/* cf-test
purpose = "Promote a structural class into static storage"
clauses = ["meta.define.static"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int a, b;
};
constexpr auto p = std::define_static_object(X{20, 22});
int main() { return p->a + p->b; }
