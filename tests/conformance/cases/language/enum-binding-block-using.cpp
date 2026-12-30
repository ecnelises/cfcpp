/* cf-test
purpose = "Preserve the tag brought into a block by a using-declaration."
clauses = ["dcl.type.elab", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace N {
enum E { v = 42 };
}
int main() {
  using N::E;
  enum E e = N::v;
  return int(e);
}
