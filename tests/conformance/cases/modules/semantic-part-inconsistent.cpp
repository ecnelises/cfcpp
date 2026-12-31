/* cf-test
purpose = "Reject an object definition of the wrong type after a partition declaration."
clauses = ["module.unit", "module.import", "basic.def"]
mode = "diagnose"
units = ["units/semantic_part_inconsistent_0.cppm"]
code = "E.decl.redefinition"
*/
export module semantic_part_inconsistent;
export import :core;

int data = 40; // cf-fail
