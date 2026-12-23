/* cf-test
purpose = "A declaration by value needs no complete parameter or result class."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static_assert(sizeof(T) > 8);
};
X<int> run(X<int>);
int main() { return 42; }
