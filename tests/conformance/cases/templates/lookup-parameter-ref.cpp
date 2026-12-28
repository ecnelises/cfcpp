/* cf-test
purpose = "Preserve the definition-time lookup set for a reference to a fixed specialization."
clauses = ["temp.dep.candidate", "temp.dep.type", "over.match.oper"]
mode = "run"
result = 42
*/
template<class T> struct Wrap {};

template<class T> int operator+(const T &, const T &) { return 20; }
template<class T> int fixed(const Wrap<int> &x) { return x + x; }
template<class T> int late(const Wrap<T> &x) { return x + x; }
int operator+(const Wrap<int> &, const Wrap<int> &) { return 22; }
int main() {
  Wrap<int> a{};
  return fixed<int>(a) + late<int>(a);
}
