/* cf-test
purpose = "Align the first element after array allocation overhead and return the original size for populated and empty arrays."
clauses = ["expr.new", "expr.delete", "class.free", "basic.align"]
mode = "run"
result = 42
*/
using Size = decltype(sizeof(0));
alignas(64) unsigned char arena[4096];
Size requested;
int destroyed, released;
struct alignas(64) Item {
  int id;
  ~Item() { destroyed = destroyed * 10 + id; }
  static void *operator new[](Size n) {
    requested = n;
    return arena;
  }
  static void operator delete[](void *p, Size n) {
    if (p == arena && n == requested)
      ++released;
  }
};
int main() {
  Item *p = new Item[3]{{1}, {2}, {3}};
  if (requested < 3 * sizeof(Item) || requested % alignof(Item) != 0 ||
      static_cast<void *>(p) != arena + (requested - 3 * sizeof(Item)))
    return 1;
  delete[] p;
  if (destroyed != 321 || released != 1)
    return 2;
  p = new Item[0];
  if (requested % alignof(Item) || static_cast<void *>(p) != arena + requested)
    return 3;
  delete[] p;
  return destroyed == 321 && released == 2 ? 42 : 4;
}
