/* cf-test
purpose = "Check object representations through reflection"
clauses = ["meta.reflection.traits", "meta.unary.prop"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int n;
};
struct Y {
  char first;
  int last;
};
static_assert(has_unique_object_representations(^^X));
static_assert(!has_unique_object_representations(^^Y));
int main() { return 42; }
