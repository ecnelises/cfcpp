/* cf-test
purpose = "A using-declaration cannot export a partition function with module linkage."
clauses = ["module.unit", "module.import", "namespace.udecl", "module.interface"]
mode = "diagnose"
units = ["units/semantic_part_using_hidden_0.cppm"]
code = "E.module.linkage"
*/
export module semantic_part_using_hidden;
export import :core;

export using N::f; // cf-fail
