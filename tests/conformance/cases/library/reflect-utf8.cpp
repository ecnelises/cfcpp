/* cf-test
purpose = "Preserve non-ASCII identifiers in UTF-8"
clauses = ["meta.reflection.names"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int α;
};
constexpr auto name = u8identifier_of(^^X::α);
static_assert(name == u8"α");
int main() { return 42; }
