/* cf-test
purpose = "Count and destroy the elements of an over-aligned three-dimensional array in reverse construction order."
clauses = ["expr.new", "expr.delete", "class.free", "basic.align"]
mode = "run"
result = 42
*/
using Size = decltype(sizeof(0));
alignas(32) unsigned char arena[4096];
Size requested;
int entered, live, released, failed;
struct alignas(32) Cell {
  int id = ++entered;
  Cell() { ++live; }
  ~Cell() {
    if (id != live)
      ++failed;
    --live;
  }
  static void *operator new[](Size n) {
    requested = n;
    return arena;
  }
  static void operator delete[](void *p, Size n) {
    if (!live && p == arena && n == requested)
      ++released;
  }
};
int main() {
  auto a = new Cell[2][3][2];
  if (entered != 12 || live != 12 || a[1][2][1].id != 12 || a[0][1][0].id != 3)
    return 1;
  if (requested < 12 * sizeof(Cell) || requested % alignof(Cell) != 0)
    return 2;
  delete[] a;
  return !failed && !live && released == 1 ? 42 : 3;
}
