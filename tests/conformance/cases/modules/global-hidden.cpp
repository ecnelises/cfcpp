/* cf-test
purpose = "Global fragment helpers are invisible in ordinary lookup in another unit"
clauses = ["module.global.frag","module.import"]
mode = "diagnose"
units = ["units/legacy.cppm"]
code = "E.lookup.name"
*/
import legacy_api;
int main() { return legacy(21); } // cf-fail
