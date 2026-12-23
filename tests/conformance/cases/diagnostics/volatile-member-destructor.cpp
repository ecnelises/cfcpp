/* cf-test
purpose = "Reject a cv-qualified destructor"
clauses = ["class.mfct","class.dtor"]
mode = "diagnose"
code = "E.class.cv"
*/
struct S {
  ~S() const; // cf-fail
};
