/* cf-test
purpose = "A qualified static data member reference instantiates the class."
clauses = ["temp.inst","class.member.lookup"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static constexpr int value = 42;
};
using Y = X<int>;
int main() { return Y::value; }
