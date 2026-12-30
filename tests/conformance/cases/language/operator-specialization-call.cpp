/* cf-test
purpose = "Retain the full call operator name when specializing a member."
clauses = ["temp.expl.spec", "over.call"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  int operator()(int) const { return 1; }
};
template<> int Box<int>::operator()(int) const { return 42; }
int main() {
  Box<int> x;
  return x(7);
}
