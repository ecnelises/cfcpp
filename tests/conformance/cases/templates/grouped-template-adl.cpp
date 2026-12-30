/* cf-test
purpose = "Lookup for calls in the exception specification and body admits an associated hidden friend."
clauses = ["dcl.meaning", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct X {
  int value;
  friend int take(X x) { return x.value; }
};
template<class T> int(f)(T x) noexcept(noexcept(take(x))) { return take(x); }
int main() { return f(X{42}); }
