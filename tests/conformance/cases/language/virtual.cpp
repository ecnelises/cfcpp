/* cf-test
purpose = "Calling a virtual member through a base reference invokes the final overrider."
clauses = ["class.virtual","class.derived"]
mode = "run"
result = 42
*/
struct Base {
    virtual int f() const { return 1; }
};
struct Derived : Base {
    int f() const override { return 42; }
};
int call(const Base& x) { return x.f(); }
int main() { Derived d; return call(d); }
