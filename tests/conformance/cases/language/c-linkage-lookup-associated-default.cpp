/* cf-test
purpose = "Use the only default provided by argument-dependent lookup."
clauses = ["dcl.fct.default", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V, int = 2);
} // namespace a
extern "C" int probe(a::V x, int i) { return x.n + i; }
int main() { return probe(a::V{40}); }
