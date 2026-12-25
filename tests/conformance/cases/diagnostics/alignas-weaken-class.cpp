/* cf-test
purpose = "The strongest nonzero class alignment cannot be weaker than that required by a data member."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.sema"
*/
struct alignas(2) alignas(0) X { double value; }; // cf-fail
