/* cf-test
purpose = "Diagnose a second definition of one C function."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.definition"
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V v) { return v.n; }
} // namespace a
extern "C" int probe(a::V x) { return x.n; } // cf-fail
int main() { return 42; }
