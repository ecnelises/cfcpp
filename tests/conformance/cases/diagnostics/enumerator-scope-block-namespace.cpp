/* cf-test
purpose = "Prevent a local enumerator from entering the namespace during definition."
clauses = ["dcl.enum", "basic.scope.block"]
mode = "diagnose"
code = "E.lookup.name"
*/
namespace N {
int run() {
  enum E : int { A = 2, B = N::A + A }; // cf-fail
  return B;
}
} // namespace N
int main() { return N::run(); }
