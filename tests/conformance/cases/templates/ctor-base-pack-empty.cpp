/* cf-test
purpose = "Remove an empty base expansion before a member initializer."
clauses = ["temp.variadic", "class.base.init"]
mode = "run"
result = 42
*/
template <class... Bases> struct Tagged : Bases... {
  int value;
  template <class... Values>
  Tagged(int n, Values... vs) : Bases(vs)..., value(n) {}
};
int main() {
  Tagged<> obj(42);
  return obj.value;
}
