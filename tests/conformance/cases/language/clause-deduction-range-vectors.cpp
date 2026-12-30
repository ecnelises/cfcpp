/* cf-test
purpose = "Copy and destroy vectors initialized by varying numbers of elements in a braced range."
clauses = ["stmt.ranged", "dcl.type.auto.deduct", "vector.cons"]
mode = "run"
result = 42
*/
#include <initializer_list>
#include <vector>
int main() {
  int total = 0;
  for (auto values : {std::vector<int>{17}, {9, 10}, {6}})
    for (int v : values)
      total += v;
  return total;
}
