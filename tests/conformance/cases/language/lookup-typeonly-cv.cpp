/* cf-test
purpose = "Restore an aliased type during declaration lookahead with a local using-directive."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace lib {
struct S {
  using Type = int;
};
using Label = const S;
} // namespace lib
int main() {
  int Label = 40;
  using namespace lib;
  Label::Type n = 2;
  return n + Label;
}
