/* cf-test
purpose = "A matching later definition can follow instantiation of the grantor."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class> friend struct R;
};
X<int> x;
template<class> struct R {};
int main() { return 42; }
