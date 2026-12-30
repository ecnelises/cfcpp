/* cf-test
purpose = "A user-provided defaulted constructor cannot initialize a base with a deleted default."
clauses = ["temp.explicit", "class.default.ctor"]
mode = "diagnose"
code = "E.member.defaulted"
*/
struct B {
  B() = delete;
};
template<class T> struct X : T {
  X();
};
template<class T> X<T>::X() = default; // cf-fail
template struct X<B>;
int main() { return 42; }
