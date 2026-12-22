/* cf-test
purpose = "All specializations of a friend class template have access."
clauses = ["class.friend","temp.friend"]
mode = "run"
result = 42
*/
class X {
  int n = 42;
  template <class T> friend class Read;
};
template <class T> class Read {
public:
  static int get(X &x) { return x.n; }
};
int main() {
  X x;
  return Read<int>::get(x);
}
