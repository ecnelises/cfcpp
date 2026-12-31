/* cf-test
purpose = "Reject a second object definition after the partition supplied storage."
clauses = ["module.unit", "module.import", "basic.def.odr"]
mode = "diagnose"
units = ["units/semantic_part_object_dup_0.cppm"]
code = "E.decl.redefinition"
*/
export module semantic_part_object_dup;
export import :core;

int data = 40; // cf-fail
