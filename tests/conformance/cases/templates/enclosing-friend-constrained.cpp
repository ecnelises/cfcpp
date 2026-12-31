/* cf-test
purpose = "Match a sibling with an equivalent requires-clause in a non-template granting class."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct Outer {
  template<class T>
    requires(sizeof(T) > 0)
  class It;
  class Handle {
    int x = 42;
    template<class T>
      requires(sizeof(T) > 0)
    friend class It;
  };
  template<class T>
    requires(sizeof(T) > 0)
  class It {
    Handle h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
