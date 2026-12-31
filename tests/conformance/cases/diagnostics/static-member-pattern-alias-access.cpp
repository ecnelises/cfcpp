/* cf-test
purpose = "Keep access restrictions after qualification through an alias."
clauses = ["temp.spec", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct S {
private:
  template<class T> static constexpr int n = 1;
};
using A = S;
template<class T> constexpr int A::n<T *> = 42;
int main() { return A::n<int *>; } // cf-fail
