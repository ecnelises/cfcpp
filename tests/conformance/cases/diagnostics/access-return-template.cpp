/* cf-test
purpose = "A template argument remains inaccessible when it occurs in a free function return type"
clauses = ["class.access", "temp.arg.type"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> struct Box { T value; };
class Table { using Key = int; };
Box<Table::Key> get() { return {42}; } // cf-fail
