/* cf-test
purpose = "Accept reference declarators for known nested types and disambiguate non-type operands in the same block."
clauses = ["temp.res", "dcl.ref", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct Model {
  using Number = int;
  static constexpr int factor = 2;
  struct Entry { int value; };
};
template<class T> int make(T n) {
  Model::Number &ref = n;
  Model::Entry &&item = Model::Entry{ref + 2};
  Model::factor * n;
  Model::factor & n;
  Model::factor && n;
  return item.value;
}
int main() { return make(40); }
