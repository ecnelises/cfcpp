/* cf-test
purpose = "An import declaration must inhabit global namespace scope"
clauses = ["module.import"]
mode = "diagnose"
units = ["units/entities.cppm"]
code = "E.module.scope"
*/
namespace n {
import entities; // cf-fail
}
