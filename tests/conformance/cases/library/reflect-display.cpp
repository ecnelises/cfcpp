/* cf-test
purpose = "Distinguish an identifier from a qualified display string"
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
static_assert(identifier_of(^^X::a) == "a");
static_assert(display_string_of(^^X::a) == "X::a");
int main() { return 42; }
