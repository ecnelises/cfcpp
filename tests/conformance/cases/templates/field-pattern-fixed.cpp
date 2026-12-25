/* cf-test
purpose = "Bind a fixed class and a nested alias in an aggregate template with a defaulted integer argument."
clauses = ["temp.inst", "temp.res", "temp.alias"]
mode = "run"
result = 42
*/
namespace schema {
struct Tag { int id; };
template<class T, int N> using Row = T[N + 1];
template<class T, int N = 1> class Batch final {
public:
  Tag tag;
  Row<T, N> cells;
  mutable int visits;
};
}
struct Tag {};
int main() {
  const schema::Batch<int> b{{20}, {0, 21}, 0};
  return b.tag.id + b.cells[1] + ++b.visits;
}
