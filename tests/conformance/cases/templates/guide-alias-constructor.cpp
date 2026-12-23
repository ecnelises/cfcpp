/* cf-test
purpose = "Use class aliases in the signature of a constructor template"
clauses = ["over.match.class.deduct","temp.deduct.call"]
mode = "run"
result = 42
hosted = false
*/
template <typename T> struct W {
  using Value = T;
  T value;
  template <class U> W(Value v, U u) : value(v + u) {}
};
int main() {
  W w(40, 2L);
  return w.value;
}
