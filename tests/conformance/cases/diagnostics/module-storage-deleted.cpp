/* cf-test
purpose = "Respect a deleted scalar allocation function imported from a named module."
clauses = ["module.interface", "module.import", "class.free", "dcl.fct.def.delete"]
units = ["units/semantic_blocked.cppm"]
mode = "diagnose"
code = "E.overload.deleted"
*/
import semantic_blocked;
Item *make() {
  return new Item; // cf-fail
}
