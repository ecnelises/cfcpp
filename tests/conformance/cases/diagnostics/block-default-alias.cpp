/* cf-test
purpose = "A function type named by an alias cannot specify a default argument."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "diagnose"
code = "E.param.default"
*/
using Fn = int(int n = 42); // cf-fail
