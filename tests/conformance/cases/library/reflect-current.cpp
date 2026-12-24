/* cf-test
purpose = "Find the enclosing class and static function"
clauses = ["meta.reflection.scope"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  static consteval bool test() {
    return current_class() == (^^X) && current_function() == ^^X::test;
  }
};
static_assert(X::test());
int main() { return 42; }
