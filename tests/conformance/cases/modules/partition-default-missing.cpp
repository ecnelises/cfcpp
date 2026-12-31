/* cf-test
purpose = "Diagnose a missing trailing default on the new primary declaration."
clauses = ["module.import", "dcl.fct.default"]
mode = "diagnose"
units = ["units/part_defaults_missing_core.cppm"]
code = "E.param.default"
*/
export module part_defaults_missing;
export import :core;

export int f(int = 40, int); // cf-fail
