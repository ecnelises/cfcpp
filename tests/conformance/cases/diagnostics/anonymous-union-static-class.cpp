/* cf-test
purpose = "Reject storage classes on anonymous union members."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.storage"
*/
struct S {
  static union { // cf-fail
    int i;
    double d;
  };
};
