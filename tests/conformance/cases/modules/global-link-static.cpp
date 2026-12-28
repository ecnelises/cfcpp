/* cf-test
purpose = "Resolve a static data member of a class declared in a linkage specification."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_static.cppm"]
mode = "run"
result = 42
*/
namespace wire {
struct Store {
  static int x;
};
} // namespace wire
int main() { return wire::Store::x; }
