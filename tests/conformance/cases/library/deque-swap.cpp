/* cf-test
purpose = "Preserve element addresses and iterators across a container swap."
clauses = ["container.requirements.general","deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> a{1, 2, 42}, b{7};
  auto i = a.begin() + 2;
  auto p = &b[0];
  a.swap(b);
  return i == b.begin() + 2 && p == &a.front() ? *i : 1;
}
