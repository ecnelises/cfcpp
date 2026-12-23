/* cf-test
purpose = "Require volatile to match when overriding a volatile member"
clauses = ["class.mfct","class.virtual"]
mode = "diagnose"
code = "E.virtual.override"
*/
struct B {
  virtual int f() volatile;
};
struct D : B {
  int f() override; // cf-fail
};
