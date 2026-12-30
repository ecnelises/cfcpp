/* cf-test
purpose = "An uninitialized reference member prevents a user-provided defaulted definition."
clauses = ["temp.explicit", "class.default.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
template<class T> struct X {
  T &ref;
  X();
};
template<class T> X<T>::X() = default; // cf-fail
template struct X<int>;
int main() { return 42; }
