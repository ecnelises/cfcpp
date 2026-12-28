/* cf-test
purpose = "Diagnose a deleted default constructor at the constructor responsible for a virtual base."
clauses = ["class.mi", "class.base.init", "dcl.fct.def.delete"]
mode = "diagnose"
code = "E.overload.deleted"
*/
struct Root {
  Root() = delete;
  Root(int) {}
};
struct Arm : virtual Root {
  Arm() : Root(1) {}
};
struct Top : Arm {
  Top() : Arm() {} // cf-fail
};
int main() { Top t; }
