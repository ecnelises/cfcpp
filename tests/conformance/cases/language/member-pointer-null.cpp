/* cf-test
purpose = "Null data and function member pointers survive conversion to a derived class. Non-null members compare by identity."
clauses = ["conv.mem","conv.bool","expr.eq","expr.mptr.oper"]
mode = "run"
result = 42
*/
struct First { long a; };
struct Base { int n; int get() { return n; } };
struct Final : First, Base {};
int main() {
    int Base::*data = nullptr;
    int (Base::*method)() = nullptr;
    int Final::*d = data;
    int (Final::*f)() = method;
    if (d || f || d != nullptr || nullptr != f) return 1;
    d = &Base::n;
    f = &Base::get;
    if (d != &Base::n || f != &Base::get) return 2;
    Final x;
    x.*d = 42;
    return (x.*f)();
}
