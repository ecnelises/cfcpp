/* cf-test
purpose = "Do not expose a module-linkage variable through a re-export."
clauses = ["basic.link", "module.reach", "module.import"]
mode = "diagnose"
code = "E.lookup.name"
units = ["units/counters.cppm", "units/counters_api.cppm"]
*/
import counters_api;
int f() { return private_count; } // cf-fail
