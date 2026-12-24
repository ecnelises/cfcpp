/* cf-test
purpose = "Query packed field widths and bit positions"
clauses = ["meta.reflection.layout", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  unsigned a : 3;
  unsigned b : 4;
};
static_assert(offset_of(^^X::b).bits == 3);
static_assert(is_bit_field(^^X::b));
static_assert(bit_size_of(^^X::b) == 4);
int main() { return 42; }
