/* cf-test
purpose = "Apply definition-time lookup to an abbreviated template with no call arguments"
clauses = ["temp.res", "dcl.fct"]
mode = "diagnose"
code = "E.lookup.name"
*/
int f(auto) {
  return missing(); // cf-fail
}
