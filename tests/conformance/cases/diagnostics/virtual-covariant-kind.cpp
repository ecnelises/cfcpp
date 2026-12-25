/* cf-test
purpose = "Reject override mixing pointer and reference return types."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.signature"
*/
struct Base {};
struct Derived : Base {};
struct P {
  virtual Base *make();
};
struct Q : P {
  Derived &make() override; // cf-fail
};
