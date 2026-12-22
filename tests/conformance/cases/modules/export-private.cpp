/* cf-test
purpose = "A private module fragment cannot introduce another export"
clauses = ["module.private.frag","module.interface"]
mode = "diagnose"
code = "E.module.export"
*/
export module output;
module :private;
export int value; // cf-fail
