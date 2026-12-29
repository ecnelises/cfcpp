/* cf-test
purpose = "A member function hides a type from a nominated namespace."
clauses = ["basic.lookup.unqual", "namespace.udir"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace Box {
using M = int;
}
using namespace Box;
struct X {
  void M() {}
  M a; // cf-fail
};
int main() { return sizeof(X) ? 42 : 1; }
