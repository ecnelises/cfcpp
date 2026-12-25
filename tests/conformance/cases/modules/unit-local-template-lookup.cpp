/* cf-test
purpose = "Static function templates do not precede an implementation unit in the same named module."
clauses = ["module.import", "module.unit", "basic.link"]
mode = "diagnose"
code = "E.lookup.name"
units = ["units/local_templates.cppm"]
*/
module local_templates;
int inspect() { return probe(42); } // cf-fail
