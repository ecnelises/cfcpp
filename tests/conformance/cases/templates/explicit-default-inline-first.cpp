/* cf-test
purpose = "Define the inline constructor before both extern declarations."
clauses = ["temp.explicit", "dcl.inline"]
mode = "run"
result = 42
units = ["units/explicit-default-both.cc"]
*/
template<class T> struct X {
  int n = 42;
  X();
};
template<class T> inline X<T>::X() = default;
extern template struct X<int>;
int main() {
  X<int> x;
  return x.n;
}
