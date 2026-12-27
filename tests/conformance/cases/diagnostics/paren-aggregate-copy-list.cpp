/* cf-test
purpose = "A braced argument for a parenthesized aggregate element uses copy-list-initialization."
clauses = ["dcl.init", "dcl.init.aggr", "dcl.init.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct Item { explicit Item(int); };
struct Row { Item item; int count; };
Row invalid({1}, 2); // cf-fail
