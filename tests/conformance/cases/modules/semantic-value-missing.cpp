/* cf-test
purpose = "A variable template default for the second argument does not supply the first one."
clauses = ["module.interface", "temp.arg", "temp.param"]
units = ["units/semantic_value_id.cppm"]
mode = "diagnose"
code = "E.template"
*/
import semantic_value_id;
int main() { return width<>; } // cf-fail
