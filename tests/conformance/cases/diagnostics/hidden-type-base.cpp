/* cf-test
purpose = "A field in a direct base hides the enclosing type name."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
struct B {
  int M;
};
struct X : B {
  M a; // cf-fail
};
int main() { return sizeof(X) ? 42 : 1; }
