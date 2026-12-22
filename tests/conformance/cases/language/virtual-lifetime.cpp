/* cf-test
purpose = "Virtual calls during construction and destruction use the class of the current constructor or destructor."
clauses = ["class.cdtor","class.virtual"]
mode = "run"
result = 42
*/
int trace = 0;
struct Base {
    virtual int id() const { return 1; }
    Base() { trace = trace * 10 + id(); }
    virtual ~Base() { trace = trace * 10 + id(); }
};
struct Derived : Base {
    int id() const override { return 2; }
    Derived() { trace = trace * 10 + id(); }
    ~Derived() override { trace = trace * 10 + id(); }
};
int main() {
    { Derived d; }
    return trace == 1221 ? 42 : 1;
}
