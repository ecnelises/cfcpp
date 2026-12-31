/* cf-test
purpose = "Do not expose a non-exported function from a re-exported partition."
clauses = ["module.unit", "module.import", "module.interface"]
mode = "diagnose"
units = ["units/semantic_part_missing_export_0.cppm","units/semantic_part_missing_export.cppm"]
code = "E.lookup.name"
*/
import semantic_part_missing_export;

int main() { return hidden(); } // cf-fail
