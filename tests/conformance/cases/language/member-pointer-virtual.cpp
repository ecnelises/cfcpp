/* cf-test
purpose = "Calling a virtual member of a secondary base through a converted member pointer invokes the final overrider."
clauses = ["class.virtual","expr.mptr.oper","conv.mem"]
mode = "run"
result = 42
*/
struct A { int a; };
struct B { int b; virtual int f(int n) { return n; } };
struct D : A, B { int f(int n) override { return a + b + n; } };
int main() {
    D obj;
    obj.a = 10;
    obj.b = 20;
    int (D::*p)(int) = &B::f;
    return (obj.*p)(12);
}
