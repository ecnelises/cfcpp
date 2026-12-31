/* cf-test
purpose = "Resolve a class-qualified const reference through a namespace directive in a range declaration."
clauses = ["temp.res", "basic.lookup.qual", "stmt.ranged"]
mode = "run"
result = 42
*/
namespace Model {
struct Base {};
struct Row : Base {
  struct Cell { int value; };
};
}
using namespace Model;
template<class Callback> int visit(Row::Cell (&values)[2], Callback f) {
  int sum = 0;
  for (const Row::Cell &cell : values)
    sum += f(cell);
  return sum;
}
int main() {
  Row::Cell values[] = {{12}, {30}};
  return visit(values, [](const Row::Cell &c) { return c.value; });
}
