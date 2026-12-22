/* cf-test
purpose = "Constant initializers preserve the address of a constexpr member and the offset of a data member."
clauses = ["expr.const","expr.mptr.oper","expr.unary.op"]
mode = "run"
result = 42
*/
struct X {
    int n;
    constexpr int get(int b) const { return n + b; }
};
constexpr auto m = &X::n;
constexpr auto f = &X::get;
constexpr X x{20};
static_assert(x.*m == 20);
static_assert((x.*f)(22) == 42);
int main() { return (x.*f)(22); }
