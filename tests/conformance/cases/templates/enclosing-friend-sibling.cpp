/* cf-test
purpose = "A class template may befriend a prior sibling template used with the same argument."
clauses = ["temp.friend", "class.nest"]
mode = "run"
result = 42
*/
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
