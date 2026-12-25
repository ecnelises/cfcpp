/* cf-test
purpose = "An implicit import into an implementation unit excludes an internally linked name qualified with the global scope operator."
clauses = ["module.import", "module.unit", "basic.link"]
mode = "diagnose"
code = "E.lookup.name"
units = ["units/local_source.cppm"]
*/
module local_source;
int inspect() { return ::hidden(2); } // cf-fail
