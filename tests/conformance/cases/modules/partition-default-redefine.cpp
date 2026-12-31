/* cf-test
purpose = "Reject a second strong definition after a partition definition."
clauses = ["module.import", "dcl.fct.default", "basic.def.odr"]
mode = "diagnose"
units = ["units/part_defaults_redefine_core.cppm"]
code = "E.sema"
*/
export module part_defaults_redefine;
export import :core;

export int f(int a) { return a; } // cf-fail
