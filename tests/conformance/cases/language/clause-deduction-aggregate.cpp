/* cf-test
purpose = "Use a trailing typed pair to determine the aggregate type of the leading pair."
clauses = ["dcl.type.auto.deduct", "dcl.init.aggr"]
mode = "run"
result = 42
*/
#include <initializer_list>
struct Pair {
  int x, y;
};
int main() {
  auto list = {{3, 4}, Pair{5, 6}};
  int sum = 0;
  for (auto p : list)
    sum += p.x * p.y;
  return sum;
}
