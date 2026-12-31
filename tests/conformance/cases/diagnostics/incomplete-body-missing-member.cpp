/* cf-test
purpose = "Reject an incomplete element reached through a member call."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
struct Item;
template<class T> struct Node {
  T value; // cf-fail
};
template<class T> struct List {
  Node<T> *first = nullptr;
  constexpr void clear() {
    if (first)
      delete first;
  }
  constexpr void destroy() { clear(); }
};

struct View {
  List<Item> l;
  View() { l.destroy(); }
  ~View();
};

View::~View() = default;
int main() {
  View v;
  return 42;
}
