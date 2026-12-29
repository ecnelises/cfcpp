/* cf-test
purpose = "Keep different C++ objects ambiguous across using-directives."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace a {
int n;
}
namespace b {
int n = 42;
}
using namespace a;
using namespace b;
int main() { return n; } // cf-fail
