/* cf-test
purpose = "Reject the address of distinct functions with the same signature."
clauses = ["over.over"]
mode = "diagnose"
code = "E.overload.address"
*/
namespace a {
int probe(int);
}
namespace b {
int probe(int n) { return n; }
} // namespace b
using a::probe;
using b::probe;
int main() {
  int (*fp)(int) = &probe; // cf-fail
  return fp(42);
}
