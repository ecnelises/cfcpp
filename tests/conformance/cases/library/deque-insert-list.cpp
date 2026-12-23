/* cf-test
purpose = "Return the first inserted element for single and list insertion."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d{1, 3, 7};
  auto p = d.emplace(d.begin() + 1, 2);
  if (p != d.begin() + 1 || *p != 2)
    return 1;
  auto n = d.insert(d.end() - 1, {4, 5, 6});
  int sum = 0;
  for (int x : d)
    sum += x;
  return *n == 4 && d.back() == 7 ? sum + 14 : 2;
}
