/* cf-test
purpose = "An imported trailing default does not supply an omitted leading argument."
clauses = ["module.import", "dcl.fct.default", "over.match.viable"]
mode = "diagnose"
units = ["units/part_defaults_no_match_core.cppm","units/part_defaults_no_match.cppm"]
code = "E.overload.none"
*/
import part_defaults_no_match;

int main() {
  return sum(); // cf-fail
}
