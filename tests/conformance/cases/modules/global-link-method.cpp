/* cf-test
purpose = "Call an out-of-line const member of a globally attached class."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_method.cppm"]
mode = "run"
result = 42
*/
namespace wire {
struct Cell {
  int v;
  int add(int) const;
};
} // namespace wire
int main() { return wire::Cell{12}.add(30); }
