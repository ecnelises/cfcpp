/* cf-test
purpose = "A copied or moved view must not reuse an iterator into another view's owned array."
clauses = ["range.drop.while.overview", "range.drop.while.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Data : std::ranges::view_interface<Data> {
  int values[2] = {10, 21};
  int *begin() { return values; }
  int *end() { return values + 2; }
};
int main() {
  auto v = std::views::drop_while(Data{}, [](int n) { return n < 20; });
  auto original = v.begin();
  auto copy = v;
  auto next = copy.begin();
  if (original == next) return 1;
  auto moved = std::move(copy);
  *next = 0;
  return original != moved.begin() && moved.begin() != next ? *original + *moved.begin() : 2;
}
