/* cf-test
purpose = "Reject an ambiguous conversion at an explicit virtual base initializer."
clauses = ["class.mi", "class.base.init", "over.match"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
struct Root {
  Root(int) {}
  Root(double) {}
};
struct Arm : virtual Root {
  Arm() : Root(1) {}
};
struct Top : Arm {
  Top() : Root(1L), Arm() {} // cf-fail
};
int main() { Top t; }
