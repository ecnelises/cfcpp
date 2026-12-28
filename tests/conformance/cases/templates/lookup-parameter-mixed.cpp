/* cf-test
purpose = "Distinguish dependent value arguments nested inside a type argument for operator lookup."
clauses = ["temp.dep.candidate", "temp.dep.type", "over.match.oper"]
mode = "run"
result = 42
*/
template<class T> struct Wrap {};
template<int I> struct Index {};

template<class T> int operator+(const T &, const T &) { return 20; }
template<int I> int fixed(Wrap<Index<42>> x) { return x + x; }
template<int I> int late(Wrap<Index<I>> x) { return x + x; }
int operator+(const Wrap<Index<42>> &, const Wrap<Index<42>> &) { return 22; }
int main() {
  Wrap<Index<42>> a{};
  return fixed<42>(a) + late<42>(a);
}
