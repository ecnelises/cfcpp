/* cf-test
purpose = "A friend declaration can omit the name of a type parameter."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
    template<class> friend class It;
  };
  template<class T> class It {
    Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
int main() {
  Outer::It<int> i;
  return i.run();
}
