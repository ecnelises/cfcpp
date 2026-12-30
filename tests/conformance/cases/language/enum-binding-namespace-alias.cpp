/* cf-test
purpose = "Qualify the enum name with a namespace alias."
clauses = ["dcl.type.elab", "namespace.alias"]
mode = "run"
result = 42
*/
namespace N {
enum E { v = 42 };
}
namespace M = N;
using X = enum M::E;
int main() {
  X x = M::v;
  return x;
}
