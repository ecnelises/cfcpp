/* cf-test
purpose = "Resolve a conversion after substituting a dependent operand."
clauses = ["over.built", "temp.dep"]
mode = "run"
result = 42
*/
template<class T> struct X {
  T t;
  operator T() const { return t; }
};
template<class T> int f(X<T> x) { return ~x; }
int main() { return f(X<int>{~42}); }
