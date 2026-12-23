/* cf-test
purpose = "Limit erase assignments to the nearer end and destroy exactly the erased count."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int assigned = 0;
int destroyed = 0;
struct Item {
  int v;
  explicit Item(int x) : v(x) {}
  Item &operator=(Item &&x) {
    v = x.v;
    ++assigned;
    return *this;
  }
  ~Item() { ++destroyed; }
};
int main() {
  std::deque<Item> d;
  for (int i = 0; i < 20; ++i)
    d.emplace_back(i);
  assigned = destroyed = 0;
  auto p = d.erase(d.begin() + 2, d.begin() + 6);
  if (assigned > 2 || destroyed != 4 || p->v != 6)
    return 1;
  assigned = destroyed = 0;
  auto q = d.erase(d.end() - 5, d.end() - 1);
  return assigned <= 1 && destroyed == 4 && q->v == 19 ? 42 : 2;
}
