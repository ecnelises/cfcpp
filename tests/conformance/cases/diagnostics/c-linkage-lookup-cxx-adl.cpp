/* cf-test
purpose = "Diagnose equal conversions to distinct functions with C++ linkage."
clauses = ["basic.lookup.argdep"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
struct V {
  int n;
};
int probe(V);
} // namespace a
int probe(a::V x) { return x.n; }
int main() { return probe(a::V{42}); } // cf-fail
