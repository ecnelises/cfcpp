/* cf-test
purpose = "Reject an incompatible result on a variadic override."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.signature"
*/
struct A {
  virtual int f(int, ...) = 0;
};
struct D : A {
  double f(int, ...) override; // cf-fail
};
