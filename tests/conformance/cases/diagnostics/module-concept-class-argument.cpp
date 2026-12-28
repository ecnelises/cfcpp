/* cf-test
purpose = "Reject an imported constrained function whose nested specialization fails its size constraint."
clauses = ["module.interface", "module.import", "temp.constr.normal", "over.match.viable"]
units = ["units/constrained_pair.cppm"]
mode = "diagnose"
code = "E.overload.none"
*/
import constrained_pair;
int main() { return measure(1.0); } // cf-fail
