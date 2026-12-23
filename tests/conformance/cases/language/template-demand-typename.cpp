/* cf-test
purpose = "Use the class definition for a nested type in an alias declaration."
clauses = ["temp.inst","class.member.lookup"]
mode = "run"
result = 42
*/
template <class T> struct A {
  using type = T;
};
using B = A<int>;
using C = typename B::type;
int main() {
  C k = 42;
  return k;
}
