/* cf-test
purpose = "Parse a disambiguated class template in a for initializer."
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
  for (S::template A<int> v{};;)
    return v.x;
}
