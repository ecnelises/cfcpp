/* cf-test
purpose = "Diagnose two distinct types nominated by different using-directives."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace left {
struct Key {
  static constexpr int n = 1;
};
} // namespace left
namespace right {
struct Key {
  static constexpr int n = 2;
};
} // namespace right
using namespace left;
using namespace right;
int main() {
  int Key = 0;
  return Key::n + Key; // cf-fail
}
