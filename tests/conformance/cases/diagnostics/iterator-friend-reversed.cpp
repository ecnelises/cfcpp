/* cf-test
purpose = "Reversing two arguments in a friend constraint changes the declared template head."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T, class U>
concept OK = sizeof(T) >= sizeof(U);
template<class T, class U>
  requires OK<T, U>
struct Box {
  template<class A, class B>
    requires OK<B, A>
  friend struct Box; // cf-fail
};
int main() { return sizeof(Box<int, short>) ? 42 : 1; }
