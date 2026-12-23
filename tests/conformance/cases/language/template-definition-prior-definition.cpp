/* cf-test
purpose = "Retain the declaration point after an earlier static member has been instantiated."
clauses = ["class.member.lookup","temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  inline static T first = 42;
  inline static T second = first;
};
int main() {
  int x = X<int>::first;
  return X<int>::second;
}
