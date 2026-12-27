/* cf-test
purpose = "Deduce omitted arguments of an explicitly instantiated member template from the declared parameter types."
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "run"
result = 42
*/
struct Value {
  int n;
  template<class T> int plus(T v) const { return n + v; }
};
extern template int Value::plus(int) const;
template int Value::plus(int) const;
int main() { return Value{40}.plus(2); }
