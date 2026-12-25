/* cf-test
purpose = "An implicit import into an implementation unit excludes a function in an unnamed namespace."
clauses = ["module.import", "module.unit", "basic.link"]
mode = "diagnose"
code = "E.lookup.name"
units = ["units/local_source.cppm"]
*/
module local_source;
int inspect() { return extra(); } // cf-fail
