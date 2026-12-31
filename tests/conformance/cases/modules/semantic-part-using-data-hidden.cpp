/* cf-test
purpose = "Reject export of an introduced object with module linkage."
clauses = ["module.unit", "module.import", "namespace.udecl", "module.interface"]
mode = "diagnose"
units = ["units/semantic_part_using_data_hidden_0.cppm"]
code = "E.module.linkage"
*/
export module semantic_part_using_data_hidden;
export import :core;

export using N::x; // cf-fail
