/* cf-test
purpose = "A destructor qualifier requires a unique base subobject."
clauses = ["expr.prim.id.dtor", "class.dtor"]
mode = "diagnose"
code = "E.class.conversion"
*/
template<int> struct Slot {};
struct L : Slot<1> {};
struct R : Slot<1> {};
struct S : L, R {};
void bad(S &s) { s.Slot<1>::~Slot<1>(); } // cf-fail
int main() { return 42; }
