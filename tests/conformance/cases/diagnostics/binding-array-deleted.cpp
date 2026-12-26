/* cf-test
purpose = "The implicit copy of each array element must be available."
clauses = ["dcl.struct.bind", "class.copy.ctor"]
mode = "diagnose"
code = "E.copy.deleted"
*/
struct Item {
  Item() = default;
  Item(const Item &) = delete;
};
void f() {
  Item values[2];
  auto [a, b] = values; // cf-fail
}
