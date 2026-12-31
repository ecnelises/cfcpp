/* cf-test
purpose = "Declare an object using a disambiguated class template in a non-dependent class."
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
  S::template A<int> v;
  return v.x;
}
