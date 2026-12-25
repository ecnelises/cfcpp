/* cf-test
purpose = "A late defaulted copy constructor invokes each selected copy constructor exactly once."
clauses = ["dcl.fct.def.default", "class.copy.ctor"]
mode = "run"
result = 42
*/
int calls;
struct Value {
  int n;
  Value(int n) : n(n) {}
  Value(const Value &v) : n(v.n) { ++calls; }
};
struct X { Value v; X(int n) : v(n) {} X(const X &); };
X::X(const X &) = default;
int main() { X a{41}; X b = a; return b.v.n + calls; }
