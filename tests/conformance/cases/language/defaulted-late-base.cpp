/* cf-test
purpose = "Construct bases of a class with a later defaulted default constructor."
clauses = ["dcl.fct.def.default", "class.base.init"]
mode = "run"
result = 42
*/
struct Base { int n = 42; };
struct Derived : Base { Derived(); };
Derived::Derived() = default;
int main() { Derived d; return d.n; }
