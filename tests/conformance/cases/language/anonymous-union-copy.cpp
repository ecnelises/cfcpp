/* cf-test
purpose = "Retain the selected variant across constant and automatic copies."
clauses = ["class.union.anon","class.copy.ctor"]
mode = "run"
result = 42
*/
struct S {
  int tag;
  union {
    int i;
    int j;
  };
};
constexpr S x{.tag = 2, .j = 40};
constexpr S y = x;
static_assert(y.j == 40);
int main() {
  S b = y;
  b.i = b.j + b.tag;
  return b.i;
}
