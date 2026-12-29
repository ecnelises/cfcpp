/* cf-test
purpose = "An inline namespace does not take precedence over a member."
clauses = ["basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.type"
*/
inline namespace Box {
using M = int;
}
struct X {
  int M;
  M a; // cf-fail
};
int main() { return sizeof(X) ? 42 : 1; }
