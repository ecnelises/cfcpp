/* cf-test
purpose = "Reject covariant override that adds const qualification to the return type."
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
  const Derived *make() override; // cf-fail
};
