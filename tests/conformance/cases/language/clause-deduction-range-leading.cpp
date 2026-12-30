/* cf-test
purpose = "Bind a const element reference when the first aggregate clause is untyped."
clauses = ["stmt.ranged", "dcl.type.auto.deduct"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct Pair {
  int x, y;
};
int main() {
  int sum = 0;
  for (const auto &p : {{3, 4}, Pair{5, 6}})
    sum += p.x * p.y;
  return sum;
}
