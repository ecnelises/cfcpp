/* cf-test
purpose = "Out-of-class defaulting uses the move constructor of a member with deleted copying."
clauses = ["dcl.fct.def.default", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct Value {
  int n;
  Value(int n) : n(n) {}
  Value(const Value &) = delete;
  Value(Value &&v) : n(v.n) { v.n = 0; }
};
struct X { Value v; X(int n) : v(n) {} X(X &&); };
X::X(X &&) = default;
int main() { X a{42}; X b = static_cast<X &&>(a); return b.v.n - a.v.n; }
