/* cf-test
purpose = "Reject a default argument on a friend specialization."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.friend.function"
*/
template<class T> int f(T);
struct X {
  friend int f<int>(int = 1); // cf-fail
};
int main() { return 42; }
