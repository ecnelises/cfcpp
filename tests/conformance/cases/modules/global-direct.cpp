/* cf-test
purpose = "A direct declaration cannot occur between module and the named module declaration"
clauses = ["cpp.module","module.global.frag"]
mode = "diagnose"
code = "E.module.global"
*/
module;
int helper(); // cf-fail
export module empty;
