/* cf-test
purpose = "An intermediate class cannot override a final virtual member."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.final"
*/
struct V {
  virtual void f() final {}
};
struct X : virtual V {
  void f() {} // cf-fail
};
