/* cf-test
purpose = "Erase selected elements and default a braced value to the element type."
clauses = ["hive.erasure", "hive.modifiers"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
struct X {
  int a, b;
  bool operator==(const X &) const = default;
};
int main() {
  std::hive<X> h{{1, 1}, {2, 4}, {1, 1}, {3, 42}, {4, 8}};
  if (std::erase(h, {1, 1}) != 2)
    return 1;
  int n = 0;
  auto removed = std::erase_if(h, [&](const X &x) {
    ++n;
    return x.a % 2 == 0;
  });
  return removed == 2 && n == 3 && h.size() == 1 ? h.begin()->b : 2;
}
