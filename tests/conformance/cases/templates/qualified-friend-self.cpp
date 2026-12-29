/* cf-test
purpose = "All specializations can access a private member through a qualified self grant."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> class X {
  template<class> friend class ::X;
  int v = 42;

public:
  int get(X<int> &x) { return x.v; }
};
int main() {
  X<int> x;
  return X<char>{}.get(x);
}
