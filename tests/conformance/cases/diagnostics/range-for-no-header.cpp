/* cf-test
purpose = "List deduction requires the initializer_list template declaration."
clauses = ["dcl.spec.auto"]
mode = "diagnose"
code = "E.deduction.list"
*/
auto values = {1, 2}; // cf-fail
