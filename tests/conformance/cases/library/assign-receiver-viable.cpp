/* cf-test
purpose = "A trait query applies receiver viability before comparing exception specifications of member assignments."
clauses = ["class.copy.assign", "meta.unary.prop", "except.spec"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Cell {
  void operator=(const Cell&) & noexcept;
  void operator=(const Cell&) &&;
};
struct Row { Cell c[2]; };
static_assert(std::is_nothrow_copy_assignable_v<Row>);
static_assert(std::is_nothrow_move_assignable_v<Row>);
static_assert(!std::is_trivially_copy_assignable_v<Row>);
int main() { return 42; }
