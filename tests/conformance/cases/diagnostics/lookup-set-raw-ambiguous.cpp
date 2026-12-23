/* cf-test
purpose = "Do not select the last raw literal operator when lookup finds two."
clauses = ["lex.ext", "over.literal", "namespace.udir"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
int operator""_v(const char *);
}
namespace b {
int operator""_v(const char *);
}
using namespace a;
using namespace b;
int main() {
  return 42_v; // cf-fail
}
