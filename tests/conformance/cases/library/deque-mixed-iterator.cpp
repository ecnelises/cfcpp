/* cf-test
purpose = "Compare mutable and const iterators and access through a reverse iterator."
clauses = ["deque.overview","iterator.concept.random.access"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d;
  d.push_front(12);
  d.push_back(30);
  auto i = d.begin();
  const auto &c = d;
  return c.end() - i == 2 && i < c.end() && *(1 + i) == 30 ? *i + c.rbegin()[0]
                                                           : 1;
}
