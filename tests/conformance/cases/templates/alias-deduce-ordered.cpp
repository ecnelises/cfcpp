/* cf-test
purpose = "Reordering template arguments in an alias reorders the deduced types"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
template <class T, class U> struct Pair {
  T a;
  U b;
};
template <class T, class U> using Reverse = Pair<U, T>;
template <class T, class U> int read(Reverse<T, U> p) {
  static_assert(std::is_same_v<T, long>);
  return p.a + p.b;
}
int main() { return read(Pair<int, long>{40, 2}); }
