/* cf-test
purpose = "An earlier member function pack can reuse another member's parameter identifier."
clauses = ["temp.inst","temp.variadic"]
mode = "run"
result = 42
*/
template <class... T> struct F {
  template <class... U> int count(U... args) { return sizeof...(args); }
  int fun(T... args) { return sizeof...(args); }
};
using X = F<int>;
int main() {
  X x;
  return x.fun(1) + x.count(1, 2, 3) + 38;
}
