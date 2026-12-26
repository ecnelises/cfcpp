/* cf-test
purpose = "Recover the containing array after a constant downcast in a union, dynamic array or separately constructed allocator element."
clauses = ["expr.static.cast", "expr.add", "expr.const", "allocator.members"]
mode = "run"
result = 42
*/
#include <memory>
struct Left {
  int pad;
};
struct Base {
  int value = 14;
};
struct Pair : Left, Base {};
constexpr int read(Pair *row) {
  Base *base = row + 1;
  auto p = static_cast<Pair *>(base);
  return p - row == 1 && p + 2 == row + 3 ? p->value : 0;
}
constexpr int test() {
  union Matrix {
    Pair rows[2][3];
    int other;
  };
  Matrix m{.rows = {}};
  int n = read(m.rows[1]);
  Pair *p = new Pair[3]{};
  n += read(p);
  delete[] p;
  std::allocator<Pair> a;
  p = a.allocate(3);
  std::construct_at(p + 1);
  n += read(p);
  std::destroy_at(p + 1);
  a.deallocate(p, 3);
  return n;
}
static_assert(test() == 42);
int main() { return test(); }
