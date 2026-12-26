/* cf-test
purpose = "An exception escaping an element operation terminates even under a sequenced policy."
clauses = ["algorithms.parallel.exceptions"]
mode = "vm-policy"
code = "E.vm.terminate"
*/
#include <algorithm>
#include <execution>
int main() {
  int values[]{42};
  try {
    auto fail = [](int) { throw 1; };
    std::for_each(std::execution::seq, values, values + 1, fail); // cf-fail
  } catch (...) {
    return 1;
  }
}
