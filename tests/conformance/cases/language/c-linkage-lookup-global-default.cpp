/* cf-test
purpose = "Use the only default found in the global namespace."
clauses = ["dcl.fct.default"]
mode = "run"
result = 42
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V, int);
} // namespace a
extern "C" int probe(a::V x, int i = 2) { return x.n + i; }
int main() { return probe(a::V{40}); }
