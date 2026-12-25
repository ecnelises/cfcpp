/* cf-test
purpose = "Reject covariant override whose returned class derives privately from the base return class."
clauses = ["class.virtual"]
mode = "diagnose"
code = "E.virtual.signature"
*/
struct Base {};
struct Derived : private Base {};
struct P {
  virtual Base *make();
};
struct Q : P {
  Derived *make() override; // cf-fail
};
