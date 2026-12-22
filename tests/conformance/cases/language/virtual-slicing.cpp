/* cf-test
purpose = "A copy into a base object has the dynamic type of the destination."
clauses = ["class.virtual","class.derived"]
mode = "run"
result = 42
*/
struct Base { virtual int get() const { return 42; } };
struct Derived : Base { int get() const override { return 1; } };
int by_value(Base b) { return b.get(); }
int main() { Derived d; return by_value(d); }
