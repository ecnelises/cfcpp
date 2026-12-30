/* cf-test
purpose = "Supply the template argument of an addition operator in a specialized class."
clauses = ["temp.expl.spec", "temp.arg.explicit"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  template<class U> int operator+(U) const { return 0; }
};
template<> template<> int Box<float>::operator+ <int>(int v) const {
  return 38 + v;
}
int main() {
  Box<float> x;
  return x + 4;
}
