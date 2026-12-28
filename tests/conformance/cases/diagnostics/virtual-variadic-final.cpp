/* cf-test
purpose = "Reject overriding a final variadic member."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.final"
*/
struct A {
  virtual int f(int, ...) final;
};
struct D : A {
  int f(int, ...) override; // cf-fail
};
