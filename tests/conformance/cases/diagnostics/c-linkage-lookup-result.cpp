/* cf-test
purpose = "Reject differing return types even when the function is unused."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace a {
struct V {
  int n;
};
extern "C" long probe(V);
} // namespace a
extern "C" int probe(a::V x) { return x.n; } // cf-fail
int main() { return 42; }
