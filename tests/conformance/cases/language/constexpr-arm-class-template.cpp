/* cf-test
purpose = "Skip a discarded dependent declaration in a class template member."
clauses = ["stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct A {
  static int f() {
    if constexpr (false) {
      typename T::no b;
    }
    return 42;
  }
};
int main() { return A<int>::f(); }
