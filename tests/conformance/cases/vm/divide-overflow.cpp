/* cf-test
purpose = "The signed quotient of the minimum value and negative one is unrepresentable."
clauses = ["expr.mul"]
mode = "vm-ub"
code = "E.vm.ub.division"
*/
#include <climits>
int main() {
    int n = INT_MIN;
    return n / -1; // cf-fail
}
