/* cf-test
purpose = "Reject an override that omits an ellipsis."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.override"
*/
struct A {
  virtual int f(int, ...) = 0;
};
struct D : A {
  int f(int) override; // cf-fail
};
