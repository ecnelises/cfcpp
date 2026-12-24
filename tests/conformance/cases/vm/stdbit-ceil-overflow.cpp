/* cf-test
purpose = "Reject a bit ceiling that cannot be represented in the result type."
clauses = ["stdbit.h.syn"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <stdbit.h>
int main() {
  return stdc_bit_ceil_uc(129); // cf-fail
}
