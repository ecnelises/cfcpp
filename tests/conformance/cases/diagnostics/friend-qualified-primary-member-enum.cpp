/* cf-test
purpose = "An enumeration cannot own a member function template."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
enum class E {};
struct X {
  template<class T> friend int E::f(T); // cf-fail
};
int main() { return 42; }
