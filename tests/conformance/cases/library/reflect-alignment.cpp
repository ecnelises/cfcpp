/* cf-test
purpose = "Account for inter-member padding in a record"
clauses = ["meta.reflection.layout"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  char a;
  int b;
};
static_assert(offset_of(^^X::b).bytes == 4);
static_assert(alignment_of(^^X) == 4);
static_assert(size_of(^^X) == 8);
int main() { return 42; }
