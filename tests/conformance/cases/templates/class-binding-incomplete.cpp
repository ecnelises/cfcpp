/* cf-test
purpose = "A pointer alone does not instantiate a class with a dependent bit-field width."
clauses = ["temp.inst", "class.bit"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  static constexpr int n = sizeof(T) - 1;
  unsigned x : n;
};
Box<char> *p;
int main() { return p == nullptr ? 42 : 1; }
