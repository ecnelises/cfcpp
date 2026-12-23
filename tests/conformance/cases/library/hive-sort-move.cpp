/* cf-test
purpose = "Sort move-only values across holes and leave every value live when comparison throws."
clauses = ["hive.operations"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
#include <memory>
using namespace std;
int main() {
  hive<unique_ptr<int>> h(hive_limits(2, 2));
  for (int i = 0; i < 7; ++i)
    h.emplace(new int((i * 5) % 7));
  h.erase(next(h.begin(), 4));
  int n = 0;
  try {
    h.sort([&](const auto &x, const auto &y) {
      if (++n == 3)
        throw 1;
      return *x < *y;
    });
    return 1;
  } catch (int) {
  }
  if (h.size() != 6)
    return 2;
  for (const auto &v : h)
    if (!v)
      return 3;
  h.sort([](const auto &x, const auto &y) { return *x < *y; });
  int prev = -1;
  for (const auto &v : h) {
    if (*v <= prev)
      return 4;
    prev = *v;
  }
  return prev == 5 ? 42 : 5;
}
