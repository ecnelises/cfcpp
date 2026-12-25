/* cf-test
purpose = "Arrow access uses the current inner iterator."
clauses = ["range.join.overview", "range.join.iterator"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <ranges>
int main() {
  struct Point { int x; };
  Point rows[][1]{{{20}}, {{22}}};
  auto v = rows | std::views::join;
  auto i = v.begin();
  int n = i->x;
  ++i;
  return n + i->x;
}
