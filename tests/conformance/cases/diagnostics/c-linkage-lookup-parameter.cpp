/* cf-test
purpose = "Reject conflicting parameter types across namespaces."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V *);
} // namespace a
extern "C" int probe(a::V x) { return x.n; } // cf-fail
int main() { return 42; }
