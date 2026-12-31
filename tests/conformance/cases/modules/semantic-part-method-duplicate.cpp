/* cf-test
purpose = "Reject an out-of-line redefinition of a method already supplied by a named partition."
clauses = ["module.unit", "module.import", "basic.def.odr"]
mode = "diagnose"
units = ["units/semantic_part_method_duplicate_0.cppm"]
code = "E.sema"
*/
export module semantic_part_method_duplicate;
export import :core;

int S::f() { return 21; } // cf-fail
