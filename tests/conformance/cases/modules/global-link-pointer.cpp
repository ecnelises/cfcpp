/* cf-test
purpose = "Resolve a pointer to a cv-qualified globally attached type."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_pointer.cppm"]
mode = "run"
result = 42
*/
namespace wire {
struct Cell {
  int value;
};
int find(const Cell *);
} // namespace wire
int main() {
  wire::Cell c{42};
  return wire::find(&c);
}
