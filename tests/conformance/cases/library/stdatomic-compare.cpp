/* cf-test
purpose = "Perform comparison and exchange through the global declarations."
clauses = ["stdatomic.h.syn", "atomics.nonmembers"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <stdatomic.h>
int main() {
  atomic_long p(3);
  long v = 3;
  if (!atomic_compare_exchange_strong(&p, &v, 42))
    return 1;
  return atomic_load<long>(&p);
}
