/* cf-test
purpose = "An ordinary constructor wins an otherwise equal match against a constructor template."
clauses = ["over.match.ctor","over.match.best"]
mode = "run"
result = 42
*/
template<class T> struct Value {
  int n;
  Value(T) : n(42) {}
  template<class U> Value(U) : n(3) {}
};
int main(){ return Value<int>(1).n; }
