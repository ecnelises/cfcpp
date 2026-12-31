/* cf-test
purpose = "Diagnose incomplete node storage reached from a constexpr destructor."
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
  constexpr ~List() { clear(); }
};

struct View {
  List<Item> l;
  View() {}
  ~View();
};

View::~View() = default;
int main() {
  View v;
  return 42;
}
