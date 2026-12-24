#include <hive>
int main() {
  std::hive<int> h;
  auto removed = h.insert(1);
  h.insert(20);
  h.insert(22);
  h.erase(removed);
  int n = 0;
  for (int x : h)
    n += x;
  return n;
}
