/* cf-test
purpose = "The contextual identifier import is excluded from module names"
clauses = ["module.unit"]
mode = "diagnose"
code = "E.module.syntax"
*/
export module example.import; // cf-fail
