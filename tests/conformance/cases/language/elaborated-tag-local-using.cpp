/* cf-test
purpose = "Retain class identity through a block using-declaration."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
struct S {};
} // namespace N
int main() {
  using N::S;
  struct S s;
  return sizeof(s) == 1 ? 42 : 1;
}
