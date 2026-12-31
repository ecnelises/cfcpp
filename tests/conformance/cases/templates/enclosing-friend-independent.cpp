/* cf-test
purpose = "A non-template nested class may befriend a sibling class template."
clauses = ["temp.friend", "class.nest"]
mode = "run"
result = 42
*/
struct Outer {
  template<class T> class It;
  class Handle {
    int x = 42;
    template<class U> friend class It;
  };
  template<class T> class It {
    Handle h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
