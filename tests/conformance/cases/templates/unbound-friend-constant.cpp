/* cf-test
purpose = "The type of a constant template parameter can be repeated at namespace scope."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
struct X {
  template<int N> friend class F;
};
template<int V> class F {};
int main() { return 42; }
