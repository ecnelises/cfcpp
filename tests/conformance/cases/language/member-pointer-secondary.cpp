/* cf-test
purpose = "Conversion of member pointers from a second base adjusts the implicit object, including a run-time conversion of a variable."
clauses = ["conv.mem","expr.mptr.oper","class.mi"]
mode = "run"
result = 42
*/
struct Left { long l; };
struct Right {
    int r;
    int add(int n) const { return r + n; }
};
struct Both : Left, Right {};
int use(Both& b, int Right::*source, int (Right::*fn)(int) const) {
    int Both::*p = source;
    int (Both::*q)(int) const = fn;
    b.*p = 22;
    return (b.*q)(b.l);
}
int main() {
    Both b;
    b.l = 20;
    int value = use(b, &Right::r, &Right::add);
    return b.r == 22 && b.l == 20 ? value : 1;
}
