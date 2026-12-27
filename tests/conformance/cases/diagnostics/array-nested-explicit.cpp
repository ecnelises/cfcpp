/* cf-test
purpose = "A nested list for an array element cannot select an explicit constructor."
clauses = ["dcl.init", "dcl.init.aggr", "dcl.init.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct Item { explicit Item(int); };
Item values[2]{{41}, {1}}; // cf-fail
