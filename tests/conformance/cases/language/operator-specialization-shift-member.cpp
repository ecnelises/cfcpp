/* cf-test
purpose = "Keep the shift operator distinct from a following explicit argument list."
clauses = ["temp.expl.spec", "temp.arg.explicit"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  template<class U> int operator<<(U) const { return 0; }
};
template<> template<> int Box<float>::operator<< <int>(int v) const {
  return 38 + v;
}
int main() {
  Box<float> x;
  return x << 4;
}
