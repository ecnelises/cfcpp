/* cf-test
purpose = "Classify an if initializer using a disambiguated class template as a declaration."
clauses = ["temp.names", "stmt.ambig"]
mode = "run"
result = 42
*/
struct S {
  template<class U> struct A {
    int x = 42;
  };
};
int main() {
  if (S::template A<int> v{}; true)
    return v.x;
  return 0;
}
