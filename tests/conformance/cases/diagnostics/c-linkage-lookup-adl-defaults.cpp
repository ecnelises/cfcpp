/* cf-test
purpose = "Reject competing global and associated namespace defaults."
clauses = ["over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V, int = 2);
} // namespace a
extern "C" int probe(a::V x, int i = 3) { return x.n + i; }
int main() { return probe(a::V{40}); } // cf-fail
