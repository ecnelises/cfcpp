/* cf-test
purpose = "Bind an explicit template argument after the closing subscript bracket."
clauses = ["temp.expl.spec", "over.sub"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  template<class U> int operator[](U) const { return 0; }
};
template<> template<> int Box<float>::operator[]<int>(int v) const {
  return 38 + v;
}
int main() {
  Box<float> x;
  return x[4];
}
