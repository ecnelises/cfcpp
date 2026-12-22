/* cf-test
purpose = "A forwarding reference to an lvalue collapses to an lvalue reference."
clauses = ["temp.deduct.call","dcl.ref"]
mode = "run"
result = 42
*/
template<class T> void change(T&& x) { x += 2; }
int main() {
    int n = 40;
    change(n);
    return n;
}
