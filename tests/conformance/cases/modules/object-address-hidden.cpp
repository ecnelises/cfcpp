/* cf-test
purpose = "Exporting a reference makes its binding reachable without introducing the non-exported name into the importing scope."
clauses = ["module.reach", "module.import", "basic.link"]
mode = "diagnose"
code = "E.lookup.name"
units = ["units/addresses.cppm"]
*/
import addresses;
int n = distance; // cf-fail
