/* cf-test
purpose = "An interface partition cannot end with a private module fragment"
clauses = ["module.private.frag"]
mode = "diagnose"
code = "E.module.private"
*/
export module broken:part;
module :private; // cf-fail
