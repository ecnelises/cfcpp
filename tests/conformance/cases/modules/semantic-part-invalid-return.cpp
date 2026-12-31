/* cf-test
purpose = "Reject disagreement with the partition's declared return type."
clauses = ["module.unit", "module.import", "dcl.fct"]
mode = "diagnose"
units = ["units/semantic_part_invalid_return_0.cppm"]
code = "E.sema"
*/
export module semantic_part_invalid_return;
export import :core;

export long answer(int n) { return n; } // cf-fail
