/* cf-test
purpose = "The equals form of an array decomposition cannot use an explicit copy constructor."
clauses = ["dcl.struct.bind", "class.copy.ctor"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct Item {
  Item() = default;
  explicit Item(const Item &) {}
};
void f() {
  Item values[2];
  auto [a, b] = values; // cf-fail
}
