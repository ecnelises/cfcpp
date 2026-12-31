/* cf-test
purpose = "Complete a node type before instantiating the runtime cleanup body."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
struct Item;
template<class T> struct Node {
  T value;
};
template<class T> struct List {
  Node<T> *first = nullptr;
  constexpr void clear() {
    if (first)
      delete first;
  }
  ~List() { clear(); }
};

struct View {
  List<Item> l;
  View() {}
  ~View();
};
struct Item {
  int x = 42;
};
View::~View() = default;
int main() {
  View v;
  return 42;
}
