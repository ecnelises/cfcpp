/* cf-test
purpose = "An explicit target type selects an overloaded const member and permits dropping noexcept."
clauses = ["over.over","expr.mptr.oper","conv.fctptr"]
mode = "run"
result = 42
*/
struct Box {
    int f(int n) const noexcept { return n + 1; }
    int f(long n) { return n; }
};
int main() {
    const Box box{};
    int (Box::*p)(int) const = &Box::f;
    return (box.*p)(41);
}
