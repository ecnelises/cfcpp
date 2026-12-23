/* cf-test
purpose = "Preserve access through mutually befriended class templates."
clauses = ["temp.inst","class.friend"]
mode = "run"
result = 42
*/
template <class T> class R;
template <class T> class W {
  friend class R<T>;
  static int tag() { return 42; }
};
template <class T> class R {
  friend class W<T>;

public:
  int answer() { return W<T>::tag(); }
};
int main() {
  W<int> w;
  return R<int>().answer();
}
