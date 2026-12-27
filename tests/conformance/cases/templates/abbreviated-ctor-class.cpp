/* cf-test
purpose = "A member constructor template can refer to the renamed outer parameter in a mem-initializer."
clauses = ["dcl.fct", "class.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct Value {
  T n;
  explicit Value(auto);
};
template<class U> Value<U>::Value(auto x) : n{U(x)} {}
int main() { return Value<int>{42}.n; }
