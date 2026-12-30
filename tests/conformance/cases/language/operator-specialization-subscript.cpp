/* cf-test
purpose = "Bind the subscript operator as an ordinary member."
clauses = ["temp.expl.spec", "over.sub"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  int operator[](int) const { return 1; }
};
template<> int Box<int>::operator[](int) const { return 42; }
int main() {
  Box<int> x;
  return x[4];
}
