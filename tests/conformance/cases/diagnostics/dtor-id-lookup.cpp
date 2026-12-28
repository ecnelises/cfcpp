/* cf-test
purpose = "The second name in a nested destructor qualifier has to be found in the written scope."
clauses = ["expr.prim.id.dtor", "basic.lookup.qual"]
mode = "diagnose"
code = "E.dtor.type"
*/
namespace N {
struct S {};
using C = S;
} // namespace N
using Other = N::S;
void bad(N::S *p) { p->N::C::~Other(); } // cf-fail
int main() { return 42; }
