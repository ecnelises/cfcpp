/* cf-test
purpose = "Reject a weaker exception specification on a variadic override."
clauses = ["class.virtual", "except.spec"]
mode = "diagnose"
code = "E.virtual.signature"
*/
struct A {
  virtual int f(int, ...) noexcept;
};
struct D : A {
  int f(int, ...) noexcept(false) override; // cf-fail
};
