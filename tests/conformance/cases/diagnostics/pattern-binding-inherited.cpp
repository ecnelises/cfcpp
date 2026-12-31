/* cf-test
purpose = "Find a method of an indirect concrete base before a namespace typedef."
clauses = ["basic.lookup.unqual", "temp.res"]
mode = "diagnose"
code = "E.lookup.type"
*/
using Item = int;
struct Root { int Item() { return 0; } };
struct Base : Root {};
template<class T> struct Model : Base {
  Item get() { return 42; } // cf-fail
};
int main() { return sizeof(Model<char>) ? 42 : 0; }
