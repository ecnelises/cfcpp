/* cf-test
purpose = "Select the global default with explicit qualification."
clauses = ["dcl.fct.default"]
mode = "run"
result = 42
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V, int = 2);
} // namespace a
extern "C" int probe(a::V x, int i = 3) { return x.n + i; }
int main() { return ::probe(a::V{39}); }
