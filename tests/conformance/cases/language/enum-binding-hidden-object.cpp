/* cf-test
purpose = "Look past a variable hiding the enum in its namespace."
clauses = ["dcl.type.elab", "basic.lookup.elab"]
mode = "run"
result = 42
*/
namespace N {
enum E { v = 42 };
int E = 1;
} // namespace N
int main() {
  enum N::E e = N::v;
  return int(e);
}
