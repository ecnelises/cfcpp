/* cf-test
purpose = "Both pointer-to-member operators designate the selected data member and allow assignment through that glvalue."
clauses = ["dcl.mptr","expr.mptr.oper","expr.unary.op"]
mode = "run"
result = 42
*/
struct Pair { int a, b; };
int add(Pair* p, int Pair::*member, int n) {
    p->*member += n;
    return p->*member;
}
int main() {
    Pair x{40,10};
    auto p = &Pair::a;
    if (add(&x, p, 2) != 42 || x.b != 10) return 1;
    return x.*p;
}
