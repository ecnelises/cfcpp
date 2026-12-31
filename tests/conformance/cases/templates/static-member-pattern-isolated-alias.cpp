/* cf-test
purpose = "Resolve an explicit class instance through a typedef-name."
clauses = ["temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U> static constexpr int n = 0;
};
using B = A<int>;
template<> template<> constexpr int B::n<char> = 42;
int main() { return A<int>::n<char>; }
