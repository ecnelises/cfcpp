/* cf-test
purpose = "Deduce a member template argument with no template-id spelling."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  template<class U> int operator()(U) const { return 0; }
};
template<> template<> int Box<float>::operator()(int v) const { return 38 + v; }
int main() {
  Box<float> x;
  return x(4);
}
