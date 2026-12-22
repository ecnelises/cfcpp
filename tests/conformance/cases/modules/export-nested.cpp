/* cf-test
purpose = "An export block cannot contain another export declaration"
clauses = ["module.interface"]
mode = "diagnose"
code = "E.module.export"
*/
export module nested;
export {
export int value; // cf-fail
}
