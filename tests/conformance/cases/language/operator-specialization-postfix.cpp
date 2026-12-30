/* cf-test
purpose = "Select the postfix increment member using its dummy parameter."
clauses = ["temp.expl.spec", "over.inc"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  int operator++(int) const { return 1; }
};
template<> int Box<int>::operator++(int) const { return 42; }
int main() {
  Box<int> x;
  return x++;
}
