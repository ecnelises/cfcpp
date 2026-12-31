/* cf-test
purpose = "Reject export of an introduced class with module linkage."
clauses = ["module.unit", "module.import", "namespace.udecl", "module.interface"]
mode = "diagnose"
units = ["units/semantic_part_using_private_ty_0.cppm"]
code = "E.module.linkage"
*/
export module semantic_part_using_private_ty;
export import :core;

export using N::X; // cf-fail
