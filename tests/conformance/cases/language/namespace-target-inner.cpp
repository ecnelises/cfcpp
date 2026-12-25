/* cf-test
purpose = "An inner namespace hides a namespace nominated at a more distant common ancestor"
clauses = ["namespace.udir", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace A { namespace M { int n = 0; } }
namespace B {
namespace M { int n = 42; }
int f() {
  using namespace A;
  using namespace M;
  return n;
}
}
int main() { return B::f(); }
