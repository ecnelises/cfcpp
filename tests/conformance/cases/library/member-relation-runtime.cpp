/* cf-test
purpose = "The selected member matches a different class's first member before a null assignment."
clauses = ["meta.member"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Item {
  int value;
};
struct Prefix {
  int key;
  double more;
};
int main() {
  int Prefix::*member = &Prefix::key;
  if (!std::is_corresponding_member(&Item::value, member))
    return 1;
  member = nullptr;
  if (std::is_pointer_interconvertible_with_class(member))
    return 2;
  return 42;
}
