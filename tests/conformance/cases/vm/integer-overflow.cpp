/* cf-test
purpose = "The mathematical result of a signed addition is not representable."
clauses = ["expr.pre"]
mode = "vm-ub"
code = "E.vm.ub.overflow"
*/
#include <climits>
int main() {
    int n = INT_MAX;
    return n + 1; // cf-fail
}
