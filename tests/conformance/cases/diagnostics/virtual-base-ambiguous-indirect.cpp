/* cf-test
purpose = "A direct virtual base cannot merge with an indirect non-virtual occurrence."
clauses = ["conv.ptr","class.mi"]
mode = "diagnose"
code = "E.class.conversion"
*/
struct A {
  int x;
};
struct B : virtual A {};
struct C : B {};
struct D : virtual B, C {};
B *up(D *p) { return p; } // cf-fail
