/* cf-test
purpose = "Preserve parameter packs and sizeof... expressions in class template definitions across semantic module interfaces."
clauses = ["temp.variadic", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_pack_class.cppm"]
*/
import semantic_pack_class;

constexpr int check_const() {
  PackInfo<> empty{};
  PackInfo<int, double, char> three{};
  Split<int, char, bool> sp{30};
  IntCount<> iz{};
  IntCount<1, 2, 3, 4> ifour{};
  if (sizeof(empty.buf) / sizeof(int) != 1 ||
      sizeof(three.buf) / sizeof(int) != 4)
    return 1;
  return empty.count + three.count + sp.head + sp.tail + iz.n + ifour.n + 3;
}
// 0 + 3 + 30 + 2 + 0 + 4 + 3 = 42
static_assert(check_const() == 42);

int main() {
  PackInfo<int, double> two{};
  Split<int, double, char, bool> sp{30};
  IntCount<10, 20> ic{};
  if (sizeof(two.buf) / sizeof(int) != 3)
    return 1;
  return two.count + sp.head + sp.tail + ic.n + 5; // 2 + 30 + 3 + 2 + 5 = 42
}
