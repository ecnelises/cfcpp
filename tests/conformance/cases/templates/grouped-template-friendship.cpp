/* cf-test
purpose = "A friend template with a grouped name grants access to the matching definition."
clauses = ["temp.fct", "temp.friend"]
mode = "run"
result = 42
*/
template<class T> int(f)(T);
struct A {
private:
  int x = 42;
  template<class U> friend int(f)(U);
};
template<class V> int f(V v) { return v.x; }
int main() { return f(A{}); }
