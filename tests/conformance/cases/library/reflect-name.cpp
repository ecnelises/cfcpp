/* cf-test
purpose = "Promote an identifier for a runtime string view"
clauses = ["meta.reflection.names"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int a;
};
constexpr auto id = identifier_of(^^X::a);
static_assert(id == "a");
int main() { return id[0] - 55; }
