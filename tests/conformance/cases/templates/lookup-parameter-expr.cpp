/* cf-test
purpose = "Retain a non-type parameter inside a compound expression when choosing ADL candidates."
clauses = ["temp.dep.candidate", "temp.dep.type", "over.match.oper"]
mode = "run"
result = 42
*/
template<int I> struct Index {};

template<class T> int operator+(const T &, const T &) { return 20; }
template<int I> int fixed(Index<(41 + 1)> x) { return x + x; }
template<int I> int late(Index<(I + 1)> x) { return x + x; }
int operator+(const Index<(41 + 1)> &, const Index<(41 + 1)> &) { return 22; }
int main() {
  Index<(41 + 1)> a{};
  return fixed<41>(a) + late<41>(a);
}
