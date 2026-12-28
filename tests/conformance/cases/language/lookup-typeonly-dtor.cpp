/* cf-test
purpose = "A namespace object does not make a destructor alias ambiguous."
clauses = ["basic.lookup.qual", "expr.prim.id.dtor"]
mode = "run"
result = 42
*/
namespace names {
struct S {};
using Key = S;
} // namespace names
namespace obj {
int Key;
}
using namespace names;
using namespace obj;
int main() {
  S x;
  return noexcept(x.~Key()) ? 42 : 1;
}
