/* cf-test
purpose = "Different specializations can grant friendship to the entire class template."
clauses = ["class.friend","temp.friend"]
mode = "run"
result = 42
*/
template <class T> class X {
  int n = 42;
  template <class> friend class X;

public:
  int read(X<int> &x) { return x.n; }
};
int main() {
  X<int> i;
  X<long> l;
  return l.read(i);
}
