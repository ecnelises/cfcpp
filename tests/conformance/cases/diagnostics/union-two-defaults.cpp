/* cf-test
purpose = "Multiple variants cannot both have default member initializers."
clauses = ["class.union"]
mode = "diagnose"
code = "E.union.initializer"
*/
union Slot { int x = 0; int y = 1; }; // cf-fail
