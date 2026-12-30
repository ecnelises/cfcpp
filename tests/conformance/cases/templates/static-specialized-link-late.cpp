/* cf-test
purpose = "Preserve a prior specialization declaration across an intervening primary definition in both units."
clauses = ["temp.expl.spec", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/static-specialized-late.cc"]
*/
template<class T> struct Key {
  static int n;
};
template<> int Key<int>::n;
template<class T> int Key<T>::n = 2;
int main() { return Key<int>::n + Key<char>::n; }
