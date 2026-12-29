/* cf-test
purpose = "A qualified template friend cannot name an ordinary class."
clauses = ["temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.friend.type"
*/
class A {};
template<class T> struct X {
  template<int> friend struct ::A; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 1; }
