/* cf-test
purpose = "Explicit qualification selects the same earlier member template."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
    template<class U> friend class Outer::It;
  };
  template<class T> class It {
    Handle<T> h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
