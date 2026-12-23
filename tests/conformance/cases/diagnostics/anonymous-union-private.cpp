/* cf-test
purpose = "Require public non-static data members inside the anonymous union."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.anonymous"
*/
struct A {
  union {
  private:
    int i; // cf-fail

  public:
    double d;
  };
};
