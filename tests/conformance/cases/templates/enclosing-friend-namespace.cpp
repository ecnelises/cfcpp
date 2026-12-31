/* cf-test
purpose = "Find a sibling template in a class declared inside a namespace."
clauses = ["temp.friend", "class.nest"]
mode = "run"
result = 42
*/
namespace n {
struct Outer {
  template<class T> class It;
  template<class T> class Handle {
    int x = 42;
    template<class U> friend class It;
  };
  template<class T> class It {
    Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
} // namespace n
int main() {
  n::Outer::It<int> i;
  return i.run();
}
