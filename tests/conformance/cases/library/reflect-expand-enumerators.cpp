/* cf-test
purpose = "Expand a static sequence of enumerators"
clauses = ["meta.define.static", "meta.reflection.member.queries", "stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
enum class E { a = 10, b = 32 };
int main() {
  int n = 0;
  template for (constexpr auto e :
                std::define_static_array(enumerators_of(^^E))) {
    n += static_cast<int>([:e:]);
  }
  return n;
}
