/* cf-test
purpose = "The hidden object of a by-value decomposition needs an accessible non-deleted destructor."
clauses = ["dcl.struct.bind", "class.dtor"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct Item {
  int field;
  ~Item() = delete;
};
void f(Item &object) {
  auto [x] = object; // cf-fail
}
