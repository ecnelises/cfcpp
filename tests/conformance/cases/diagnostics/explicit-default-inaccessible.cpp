/* cf-test
purpose = "A private constructor can delete a containing default definition."
clauses = ["temp.explicit", "class.default.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
class B {
  B() {}
};
template<class T> struct X {
  T value;
  X();
};
template<class T> X<T>::X() = default; // cf-fail
template struct X<B>;
int main() { return 42; }
