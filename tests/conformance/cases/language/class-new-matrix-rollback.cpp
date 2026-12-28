/* cf-test
purpose = "Roll back the partial row and every complete row before releasing the full over-aligned array allocation."
clauses = ["expr.new", "expr.delete", "except.ctor", "class.free"]
hosted = true
mode = "run"
result = 42
*/
using Size = decltype(sizeof(0));
alignas(64) unsigned char arena[4096];
Size requested;
int entered, destroyed, released;
struct alignas(64) Cell {
  int n;
  Cell() : n(++entered) {
    if (n == 5)
      throw 17;
  }
  ~Cell() { destroyed = destroyed * 10 + n; }
  static void *operator new[](Size n) {
    requested = n;
    return arena;
  }
  static void operator delete[](void *p, Size n) {
    if (destroyed == 4321 && p == arena && n == requested)
      ++released;
  }
};
int main() {
  try {
    auto p = new Cell[2][3];
    delete[] p;
    return 1;
  } catch (int n) {
    return n == 17 && entered == 5 && requested >= 6 * sizeof(Cell) &&
                   requested % alignof(Cell) == 0 && destroyed == 4321 &&
                   released == 1
               ? 42
               : 2;
  }
}
