/* cf-test
purpose = "Adjacent data members do not together form an array for pointer arithmetic."
clauses = ["expr.add","expr.unary.op"]
mode = "vm-ub"
code = "E.vm.ub.bounds"
*/
struct Pair { int a, b; };
constexpr Pair p{1, 2};
constexpr const int* first = &p.a;
int main() {
    return first[1]; // cf-fail
}
