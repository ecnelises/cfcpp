/* cf-test
purpose = "Preserve qualified lookup of a class static member."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
struct F {
  static constexpr int mark = 42;
};
template<class T> int g() { return int(T::mark); }
int main() { return g<F>(); }
