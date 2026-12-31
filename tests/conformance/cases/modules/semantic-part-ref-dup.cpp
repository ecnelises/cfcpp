/* cf-test
purpose = "Reject a second default for the same reference parameter after a partition import."
clauses = ["module.unit", "module.import", "dcl.fct.default"]
mode = "diagnose"
units = ["units/semantic_part_ref_dup_0.cppm"]
code = "E.sema"
*/
export module semantic_part_ref_dup;
export import :core;

export int read(int &n = value) { return n; } // cf-fail
