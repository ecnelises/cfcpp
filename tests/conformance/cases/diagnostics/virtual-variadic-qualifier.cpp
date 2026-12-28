/* cf-test
purpose = "Reject different receiver qualification for a variadic override."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.override"
*/
struct A {
  virtual int f(int, ...) const = 0;
};
struct D : A {
  int f(int, ...) override; // cf-fail
};
