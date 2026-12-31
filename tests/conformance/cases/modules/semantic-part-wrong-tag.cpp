/* cf-test
purpose = "Do not complete a forward-declared struct as a union in the primary interface."
clauses = ["module.unit", "module.import", "dcl.type.elab"]
mode = "diagnose"
units = ["units/semantic_part_wrong_tag_0.cppm"]
code = "E.type.elaborated"
*/
export module semantic_part_wrong_tag;
export import :core;

export union S { // cf-fail
  int v;
};
