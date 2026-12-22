/* cf-test
purpose = "A complete derived class associates its base classes and can find a friend of a base."
clauses = ["basic.lookup.argdep","class.friend"]
mode = "run"
result = 42
*/
namespace base { struct Number { int n; friend int read(const Number& a) { return a.n; } }; }
namespace user { struct Child : base::Number {}; }
int main() { user::Child a; a.n = 42; return read(a); }
