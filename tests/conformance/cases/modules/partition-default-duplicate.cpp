/* cf-test
purpose = "Reject a repeated default even when both module units use the same value."
clauses = ["module.import", "dcl.fct.default"]
mode = "diagnose"
units = ["units/part_defaults_duplicate_core.cppm"]
code = "E.sema"
*/
export module part_defaults_duplicate;
export import :core;

export int f(int = 42); // cf-fail
