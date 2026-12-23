/* cf-test
purpose = "Diagnose two visible cooked numeric literal operators of the same kind."
clauses = ["lex.ext", "over.literal", "namespace.udir"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
int operator""_q(unsigned long long);
}
namespace b {
int operator""_q(unsigned long long);
}
using namespace a;
using namespace b;
int main() {
  return 42_q; // cf-fail
}
