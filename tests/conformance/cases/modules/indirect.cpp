/* cf-test
purpose = "A plain import in an interface does not re-export its dependency"
clauses = ["module.import","module.interface"]
mode = "diagnose"
units = ["units/entities.cppm","units/bridge.cppm"]
code = "E.lookup.name"
*/
import bridge;
int main() { return api::delta; } // cf-fail
