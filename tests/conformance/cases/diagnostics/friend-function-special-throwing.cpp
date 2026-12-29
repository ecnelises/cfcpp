/* cf-test
purpose = "Reject a specialization with a mismatched exception specification."
clauses = ["temp.friend", "except.spec"]
mode = "diagnose"
code = "E.friend.function"
*/
template<class T> int f(T) noexcept;
struct X {
  friend int f<int>(int); // cf-fail
};
int main() { return 42; }
