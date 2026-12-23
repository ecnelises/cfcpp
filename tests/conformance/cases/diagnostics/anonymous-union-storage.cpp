/* cf-test
purpose = "Require internal linkage for anonymous unions in external namespaces."
clauses = ["class.union.anon"]
mode = "diagnose"
code = "E.union.storage"
*/
union { // cf-fail
  int i;
  double d;
};
