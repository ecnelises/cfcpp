/* cf-test
purpose = "Limit the disambiguator of an alias template to its qualifier component."
clauses = ["temp.names", "expr.ref"]
mode = "run"
result = 42
*/
template<typename T> struct A {
  int f() { return 42; }
};
struct B : A<int> {
  template<typename T> using Base = A<T>;
};
int main() {
  B b;
  return b.template Base<int>::f();
}
