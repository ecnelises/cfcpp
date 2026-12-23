/* cf-test
purpose = "Forbid multiple designators for an anonymous union member."
clauses = ["class.union.anon","dcl.init.aggr"]
mode = "diagnose"
code = "E.init.designator"
*/
struct S {
  union {
    int i;
    int j;
  };
};
S obj{.i = 1, .j = 2}; // cf-fail
