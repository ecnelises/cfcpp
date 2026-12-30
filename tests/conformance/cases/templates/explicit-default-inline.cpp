/* cf-test
purpose = "Supply an inline constructor definition to an extern specialization in both units."
clauses = ["temp.explicit", "dcl.inline"]
mode = "run"
result = 42
units = ["units/explicit-default-inline.cc"]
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
