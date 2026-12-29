/* cf-test
purpose = "A nested class finds an enclosing data member before a global type."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
using M = int;
struct X {
  int M;
  struct Y {
    M a; // cf-fail
  };
};
int main() { return sizeof(X::Y) ? 42 : 1; }
