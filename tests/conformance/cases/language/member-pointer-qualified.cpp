/* cf-test
purpose = "The owner of a member pointer may be a qualified template-id."
clauses = ["dcl.mptr","expr.unary.op","temp.names"]
mode = "run"
result = 42
*/
namespace ns {
template<class T> struct Box {
    T n;
    T get() { return n; }
};
}
int main() {
    int ns::Box<int>::*p = &ns::Box<int>::n;
    int (ns::Box<int>::*f)() = &ns::Box<int>::get;
    ns::Box<int> x{40};
    x.*p += 2;
    return (x.*f)();
}
