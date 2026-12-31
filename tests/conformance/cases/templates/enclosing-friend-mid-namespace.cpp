/* cf-test
purpose = "Lookup across a second class scope finds an earlier declaration in the outer class."
clauses = ["dcl.type.elab", "temp.friend"]
mode = "run"
result = 42
*/
namespace n {
struct Outer {
  template<class T> class It;
  struct Mid {
    template<class T> class Handle {
      int x = 42;
      template<class U> friend class It;
    };
  };
  template<class T> class It {
    Mid::Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
} // namespace n
int main() {
  n::Outer::It<int> i;
  return i.run();
}
