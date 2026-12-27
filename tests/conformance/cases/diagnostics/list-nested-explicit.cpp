/* cf-test
purpose = "An initializer_list backing array copy-initializes each braced element."
clauses = ["dcl.init", "dcl.init.aggr", "dcl.init.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
#include <initializer_list>
struct Item { explicit Item(int); };
std::initializer_list<Item> list{{1}, {2}}; // cf-fail
