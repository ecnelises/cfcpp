/* cf-test
purpose = "A constructor may have its own explicit instantiation declaration and definition."
clauses = ["temp.explicit", "temp.mem"]
mode = "run"
result = 42
units = ["units/explicit-default-memberctor.cc"]
*/
template<class T> struct X {
  int n = 42;
  X();
};
extern template X<int>::X();
int main() {
  X<int> x;
  return x.n;
}
