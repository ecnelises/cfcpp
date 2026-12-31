/* cf-test
purpose = "A prior namespace template loses to an earlier class member template in the same namespace."
clauses = ["temp.friend", "class.nest"]
mode = "run"
result = 42
*/
namespace n {
template<class> class It;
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
} // namespace n
int main() {
  n::Outer::It<int> i;
  return i.run();
}
