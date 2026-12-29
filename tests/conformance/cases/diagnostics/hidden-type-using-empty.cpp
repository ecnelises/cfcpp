/* cf-test
purpose = "An unrelated using-directive must not change class lookup."
clauses = ["basic.lookup.unqual", "namespace.udir"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
namespace Box {}
using namespace Box;
struct X {
  int M;
  M a; // cf-fail
};
int main() { return sizeof(X) ? 42 : 1; }
