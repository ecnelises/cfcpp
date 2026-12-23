/* cf-test
purpose = "A virtual base cannot have two mem-initializers."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.sema"
*/
struct V {
  V(int) {}
};
struct X : virtual V {
  X() : V(1), V(2) {} // cf-fail
};
