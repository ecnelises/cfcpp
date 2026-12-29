/* cf-test
purpose = "Select the associated namespace default by qualification."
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
int main() { return a::probe(a::V{40}); }
