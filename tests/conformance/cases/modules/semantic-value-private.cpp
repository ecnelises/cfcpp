/* cf-test
purpose = "A private variable template used by an exported definition remains invisible in the importer."
clauses = ["module.interface", "module.import", "basic.lookup.qual"]
units = ["units/semantic_value_visibility.cppm"]
mode = "diagnose"
code = "E.lookup.name"
*/
import semantic_value_visibility;
int main() { return Original::weight<int>; } // cf-fail
