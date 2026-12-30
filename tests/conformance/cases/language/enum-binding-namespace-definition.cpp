/* cf-test
purpose = "Inject unscoped enumerators into the original namespace."
clauses = ["dcl.enum", "basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace N {
enum E : int;
}
enum N::E : int { v = 42 };
int main() {
  enum N::E e = N::v;
  return e;
}
