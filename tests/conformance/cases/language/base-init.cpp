/* cf-test
purpose = "Base constructor arguments precede derived member initialization and inherited member lookup."
clauses = ["class.derived","class.init"]
mode = "run"
result = 42
*/
struct A {
    int a;
    explicit A(int v) : a(v) {}
    int get() const { return a; }
};
struct B : A {
    int b;
    B(int v) : A(v), b(get() + 2) {}
};
int main() { B item(20); return item.a + item.b; }
