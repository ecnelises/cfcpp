/* cf-test
purpose = "Insert and erase move-only owners in the middle of the sequence."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
#include <memory>
int main() {
  std::deque<std::unique_ptr<int>> d;
  d.push_front(std::make_unique<int>(1));
  d.push_back(std::make_unique<int>(2));
  auto p = d.emplace(d.begin() + 1, std::make_unique<int>(42));
  if (**p != 42)
    return 1;
  d.erase(d.begin());
  d.pop_back();
  return *d.front();
}
