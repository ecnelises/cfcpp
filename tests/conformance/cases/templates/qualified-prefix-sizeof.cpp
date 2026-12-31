/* cf-test
purpose = "Take the size of a disambiguated template-id without treating it as a variable."
clauses = ["temp.names", "expr.sizeof"]
mode = "run"
result = 42
*/
struct S {
  template<class U> struct A {
    int x = 42;
  };
};
int main() { return sizeof(S::template A<int>) == sizeof(int) ? 42 : 1; }
