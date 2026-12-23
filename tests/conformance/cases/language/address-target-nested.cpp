/* cf-test
purpose = "Deduce two class template arguments from a nested manipulator type."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
template <class C, class T> struct Stream {
  int n = 41;
  Stream &operator<<(Stream &(*fn)(Stream &)) { return fn(*this); }
};
template <class C, class T> Stream<C, T> &step(Stream<C, T> &s) {
  ++s.n;
  return s;
}
int main() {
  Stream<char, int> os;
  os << step;
  return os.n;
}
