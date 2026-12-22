/* cf-test
purpose = "Private-fragment declarations are invisible to an importer"
clauses = ["module.private.frag","module.interface"]
mode = "diagnose"
units = ["units/private.cppm"]
code = "E.lookup.name"
*/
import restricted;
int main() { return local_factor; } // cf-fail
