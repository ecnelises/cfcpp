/* cf-test
purpose = "Copy-initializing a value parameter is checked in the immediate context of the member call, or when the enclosing assignment is defined."
clauses = ["class.copy.assign", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Cell {
  Cell(const Cell&) = delete;
  Cell& operator=(Cell) noexcept;
};
struct Row { Cell c; };
static_assert(!std::is_copy_assignable_v<Cell>);
static_assert(std::is_copy_assignable_v<Row>);
int main() { return 42; }
