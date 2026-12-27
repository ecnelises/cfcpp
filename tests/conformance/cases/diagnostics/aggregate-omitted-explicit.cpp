/* cf-test
purpose = "An omitted aggregate member in a braced list is copy-initialized from an empty initializer list."
clauses = ["dcl.init", "dcl.init.aggr", "dcl.init.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct Item { explicit Item(int = 1); };
struct Row { int n; Item item; };
Row invalid{42}; // cf-fail
