/* cf-test
purpose = "Retain all type pack elements across renamed template parameters."
clauses = ["temp.inst","temp.variadic"]
mode = "run"
result = 42
*/
template <class... Ts> struct A;
using B = A<int, long>;
template <class... Us> struct A {
  int value = sizeof...(Us);
};
int main() {
  B b;
  return b.value + 40;
}
