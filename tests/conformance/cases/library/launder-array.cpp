/* cf-test
purpose = "Keep an interior pointer within its original array."
clauses = ["ptr.launder", "basic.compound"]
mode = "run"
result = 42
*/
#include <new>
int main() {
  int values[]{1, 40, 2};
  int* p = std::launder(values + 1);
  return p[0] + p[1];
}
