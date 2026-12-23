/* cf-test
purpose = "An earlier template parameter can name the type of a constant parameter."
clauses = ["temp.concept", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class T>
concept Value = true;
template <class Value, Value V> struct Hold {
  static constexpr Value v = V;
};
int main() { return Hold<int, 42>::v; }
