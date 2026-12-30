/* cf-test
purpose = "Resolve the injected name of a nested member class template."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
struct B {
  template<class T> struct A {
    static constexpr T k = 42;
  };
};
int main() { return B::B::A<int>::A::k; }
