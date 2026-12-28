/* cf-test
purpose = "Keep a nested class argument independent when it names only concrete types."
clauses = ["temp.dep.candidate", "temp.dep.type", "over.match.oper"]
mode = "run"
result = 42
*/
template<class T> struct Wrap {};

template<class T> int operator+(const T &, const T &) { return 20; }
template<class T> int fixed(Wrap<Wrap<int>> x) { return x + x; }
template<class T> int late(Wrap<Wrap<T>> x) { return x + x; }
int operator+(const Wrap<Wrap<int>> &, const Wrap<Wrap<int>> &) { return 22; }
int main() {
  Wrap<Wrap<int>> a{};
  return fixed<int>(a) + late<int>(a);
}
