/* cf-test
purpose = "A friend of a class template does not hide a namespace type used for a field."
clauses = ["basic.lookup.unqual", "temp.friend"]
mode = "run"
result = 42
*/
struct M {
  int a;
};
template<class T> struct X {
  friend int M(X) { return 0; }
  M m;
};
int main() { return X<int>{{42}}.m.a; }
