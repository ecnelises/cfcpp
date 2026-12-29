/* cf-test
purpose = "Combine a namespace declaration with a global definition found by ordinary lookup."
clauses = ["basic.lookup.argdep", "dcl.link"]
mode = "run"
result = 42
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V);
} // namespace a
extern "C" int probe(a::V x) { return x.n; }
int main() { return probe(a::V{42}); }
