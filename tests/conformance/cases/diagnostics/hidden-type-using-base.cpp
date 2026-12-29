/* cf-test
purpose = "A field in a base prevents a using-directive from supplying a type."
clauses = ["basic.lookup.unqual", "namespace.udir"]
mode = "diagnose"
code = "E.lookup.type"
*/
namespace Box {
using M = int;
}
using namespace Box;
struct B {
  int M;
};
struct X : B {
  M a; // cf-fail
};
int main() { return sizeof(X) ? 42 : 1; }
