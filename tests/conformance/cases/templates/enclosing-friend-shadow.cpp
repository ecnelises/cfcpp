/* cf-test
purpose = "An unrelated global template with a different parameter kind does not hide the sibling template."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<int> class It;
struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
    template<class U> friend class It;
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
