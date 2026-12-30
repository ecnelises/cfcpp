/* cf-test
purpose = "Initialize the later pair from a nested list after deducing the first pair's type."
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
  for (auto p : {Pair{3, 4}, {5, 6}})
    sum += p.x * p.y;
  return sum;
}
