/* cf-test
purpose = "Postincrement and postdecrement cross an inner-range boundary."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[][1]{{20}, {22}};
  auto v = std::views::join(a);
  auto i = v.begin();
  auto first = i++;
  auto second = i--;
  return first == i && first != second ? *first + *second : 1;
}
