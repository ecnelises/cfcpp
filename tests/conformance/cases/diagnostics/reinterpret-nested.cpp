/* cf-test
purpose = "Preserve intermediate pointer qualifications in a reinterpretation."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int **p;
auto x = reinterpret_cast<const unsigned **>(p); // cf-fail
