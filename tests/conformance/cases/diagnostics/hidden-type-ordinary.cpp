/* cf-test
purpose = "A data member hides a type in a non-template class too."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
struct X {
  int M;
  M a; // cf-fail
};
int main() { return sizeof(X) ? 42 : 1; }
