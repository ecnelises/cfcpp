/* cf-test
purpose = "Two visible inline definitions may coexist with a class instantiation."
clauses = ["temp.explicit", "dcl.inline"]
mode = "run"
result = 42
units = ["units/explicit-default-afteruse.cc"]
*/
template<class T> struct X {
  int n = 42;
  X();
};
template<class T> inline X<T>::X() = default;
int main() {
  X<int> x;
  return x.n;
}
