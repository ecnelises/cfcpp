/* cf-test
purpose = "Distinguish a fixed template value from a parameter with the same value in ADL."
clauses = ["temp.dep.candidate", "temp.dep.type", "over.match.oper"]
mode = "run"
result = 42
*/
template<int I> struct Index {};

template<class T> int operator+(const T &, const T &) { return 20; }
template<int I> int fixed(Index<42> x) { return x + x; }
template<int I> int late(Index<I> x) { return x + x; }
int operator+(const Index<42> &, const Index<42> &) { return 22; }
int main() {
  Index<42> a{};
  return fixed<42>(a) + late<42>(a);
}
