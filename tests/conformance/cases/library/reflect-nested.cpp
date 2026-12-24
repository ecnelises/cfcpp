/* cf-test
purpose = "Find the namespace containing a class"
clauses = ["meta.reflection.scope", "meta.reflection.names"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
namespace n {
struct S {
  int a;
};
} // namespace n
static_assert(identifier_of(^^n::S) == "S");
static_assert(parent_of(^^n::S) == ^^n);
int main() { return 42; }
