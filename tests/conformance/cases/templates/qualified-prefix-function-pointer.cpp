/* cf-test
purpose = "A parenthesized function pointer may return a disambiguated nested type."
clauses = ["temp.names", "dcl.ambig.res"]
mode = "run"
result = 42
*/
struct S {
  template<class U> struct A {
    int x = 42;
  };
};
int main() {
  S::template A<int> (*f)() = nullptr;
  S::template A<int> v;
  return v.x;
}
