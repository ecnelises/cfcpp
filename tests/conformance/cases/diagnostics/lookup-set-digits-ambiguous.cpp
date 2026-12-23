/* cf-test
purpose = "Rank all template candidates for a numeric literal."
clauses = ["lex.ext", "over.literal", "namespace.udir"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
template <char...> int operator""_v() { return 1; }
} // namespace a
namespace b {
template <char...> int operator""_v() { return 2; }
} // namespace b
using namespace a;
using namespace b;
int main() {
  return 42_v; // cf-fail
}
