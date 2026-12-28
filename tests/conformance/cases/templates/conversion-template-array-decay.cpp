/* cf-test
purpose = "Deduce a conversion from an array reference using decay only for a value destination. Inner bounds survive and a lost outer bound is non-deduced."
clauses = ["temp.deduct.conv", "temp.alias", "conv.array"]
mode = "run"
result = 42
*/
#include <type_traits>

template<class T> using Pair = T[2];
template<class T, int N> using Rows = T[2][N];
template<class T, int N> using Array = T[N];
int pair[2] = {12, 30};
int cells[2][3] = {{1, 2, 3}, {4, 5, 42}};

struct Row {
  template<class T> operator Pair<T> &() const { return pair; }
};
struct Grid {
  template<class T, int N> operator Rows<T, N> &() const { return cells; }
};
struct Bound {
  template<class T, int N> operator Array<T, N> &() const;
};
static_assert(!std::is_convertible_v<Bound, int *>);
static_assert(std::is_convertible_v<Bound, int (&)[2]>);

int main() {
  int *p = Row{};
  int (&r)[2] = Row{};
  int (*q)[3] = Grid{};
  int (&table)[2][3] = Grid{};
  if (p != r || q != table || p[0] + r[1] != 42)
    return 1;
  return q[1][2];
}
