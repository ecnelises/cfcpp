/* cf-test
purpose = "An explicitly global template-id can name a hidden template."
clauses = ["temp.names", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class> struct M {
  int v;
};
struct X {
  int M;
  ::M<int> x;
};
int main() { return X{2, {42}}.x.v; }
