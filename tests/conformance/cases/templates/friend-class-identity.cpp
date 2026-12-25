/* cf-test
purpose = "A friend grant from a class template denotes the corresponding later namespace class."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
template<class T> class Secret {
  friend struct Reader;
  T answer = 42;
};
struct Reader { int get(Secret<int> x) { return x.answer; } };
int main() { return Reader{}.get({}); }
