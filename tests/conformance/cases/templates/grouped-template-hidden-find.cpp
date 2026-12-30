/* cf-test
purpose = "Argument-dependent lookup discovers an inline friend template with a grouped name."
clauses = ["temp.fct", "basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct X {
  template<class T> friend int(f)(X, T t) { return t; }
};
int main() { return f(X{}, 42); }
