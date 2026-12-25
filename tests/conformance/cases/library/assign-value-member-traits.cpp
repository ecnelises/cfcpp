/* cf-test
purpose = "A member assignment accepting its source by value makes the enclosing assignment nontrivial and potentially throwing."
clauses = ["class.copy.assign", "meta.unary.prop"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Cell {
  int x;
  Cell& operator=(Cell v) { x = v.x; return *this; }
};
struct Row { Cell c; };
static_assert(std::is_copy_assignable_v<Row>);
static_assert(!std::is_trivially_copy_assignable_v<Row>);
static_assert(!std::is_nothrow_copy_assignable_v<Row>);
static_assert(!std::is_trivially_copyable_v<Row>);
int main() { return 42; }
