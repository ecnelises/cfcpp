/* cf-test
purpose = "Supply the extra argument when both scopes provide a default."
clauses = ["over.match.best"]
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
int main() { return probe(a::V{38}, 4); }
