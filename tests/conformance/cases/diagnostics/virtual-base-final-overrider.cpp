/* cf-test
purpose = "Two sibling overrides require a unique final overrider."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.overrider"
*/
struct A {
  virtual int f() { return 1; }
};
struct B : virtual A {
  int f() override { return 2; }
};
struct C : virtual A {
  int f() override { return 3; }
};
struct D : B, C {}; // cf-fail
