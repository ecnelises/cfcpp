/* cf-test
purpose = "A typedef declaration cannot specify a default function argument."
clauses = ["dcl.fct.default", "basic.scope.block"]
mode = "diagnose"
code = "E.param.default"
*/
typedef int F(int n = 42); // cf-fail
