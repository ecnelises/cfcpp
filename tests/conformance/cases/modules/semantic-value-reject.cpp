/* cf-test
purpose = "Reject the imported overload when its variable template constraint is false."
clauses = ["module.interface", "temp.constr", "over.match.viable"]
units = ["units/semantic_value_predicate.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import semantic_value_predicate;
int main() { return large_only('a'); } // cf-fail
