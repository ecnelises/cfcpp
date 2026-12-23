/* cf-test
purpose = "Define a conversion function in a nested class of a class template."
clauses = ["temp.mem.class","class.conv.fct"]
mode = "run"
result = 42
*/
template <class T> struct X {
  struct A {
    T n;
    operator T() const;
  };
};
template <class V> X<V>::A::operator V() const { return n; }
int main() {
  X<int>::A a{42};
  return a;
}
