/* cf-test
purpose = "Bind an enclosing template with both type and constant parameters."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
namespace n {
struct Outer {
  template<class T, int I> class It;
  template<class T> class Handle {
    int x = 42;
    template<class U, int N> friend class It;
  };
  template<class T, int I> class It {
    Handle<int> h;

  public:
    int run() { return h.x; }
  };
};
} // namespace n
int main() {
  n::Outer::It<int, 4> i;
  return i.run();
}
