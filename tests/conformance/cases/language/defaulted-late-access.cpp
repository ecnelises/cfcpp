/* cf-test
purpose = "A protected base constructor remains accessible when an out-of-class default definition invokes it."
clauses = ["dcl.fct.def.default", "class.base.init"]
mode = "run"
result = 42
*/
struct Base {
  int value;
protected:
  Base() : value(42) {}
};
struct Derived : Base { Derived(); };
Derived::Derived() = default;
int main() { Derived value; return value.value; }
