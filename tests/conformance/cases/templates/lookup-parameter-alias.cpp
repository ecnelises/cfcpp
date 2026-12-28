/* cf-test
purpose = "Test dependence before expanding an alias with a fixed or dependent argument."
clauses = ["temp.dep.candidate", "temp.dep.type", "over.match.oper"]
mode = "run"
result = 42
*/
template<class T> struct Wrap {};
template<class E> using Box = Wrap<Wrap<E>>;
template<class T> int operator+(const T &, const T &) { return 20; }
template<class T> int fixed(Box<int> x) { return x + x; }
template<class T> int late(Box<T> x) { return x + x; }
int operator+(const Box<int> &, const Box<int> &) { return 22; }
int main() {
  Box<int> a{};
  return fixed<int>(a) + late<int>(a);
}
