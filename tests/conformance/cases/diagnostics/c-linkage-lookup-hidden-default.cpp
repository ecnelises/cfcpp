/* cf-test
purpose = "Do not borrow an associated default in a globally qualified call."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.overload.none"
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V, int = 2);
} // namespace a
extern "C" int probe(a::V x, int i) { return x.n + i; }
int main() { return ::probe(a::V{40}); } // cf-fail
