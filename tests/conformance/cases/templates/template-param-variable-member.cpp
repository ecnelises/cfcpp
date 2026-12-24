/* cf-test
purpose = "Use a static data member template as the argument."
clauses = ["temp.arg.template", "temp.mem"]
mode = "run"
result = 42
years = [26]
*/
struct Source {
  template <class> static constexpr int value = 42;
};
template <template <class> auto V> int read() { return V<int>; }
int main() { return read<Source::value>(); }
