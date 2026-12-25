/* cf-test
purpose = "A deleted member copy constructor prevents an out-of-class defaulted copy definition."
clauses = ["dcl.fct.def.default", "class.copy.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct Item { Item(const Item &) = delete; };
struct Box { Item item; Box(const Box &); };
Box::Box(const Box &) = default; // cf-fail
