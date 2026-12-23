/* cf-test
purpose = "A block alias can hide a namespace concept in a template argument."
clauses = ["temp.concept", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class T>
concept Kind = true;
template <class T> struct Use {
  T v;
};
int main() {
  using Kind = int;
  Use<Kind> a{42};
  return a.v;
}
