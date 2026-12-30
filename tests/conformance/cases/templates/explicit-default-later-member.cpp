/* cf-test
purpose = "An earlier class instantiation does not instantiate a member first defined later."
clauses = ["temp.explicit", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct X {
  X();
};
extern template struct X<int>;
template struct X<int>;
template<class T> X<T>::X() = default;
template X<int>::X();
int main() { return 42; }
