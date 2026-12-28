/* cf-test
purpose = "Require an initializer of an indirect virtual base with no default constructor."
clauses = ["class.mi", "class.base.init", "class.default.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
struct Root {
  Root(int) {}
};
struct Arm : virtual Root {
  Arm() : Root(1) {}
};
struct Top : Arm {
  Top() : Arm() {} // cf-fail
};
int main() { Top t; }
