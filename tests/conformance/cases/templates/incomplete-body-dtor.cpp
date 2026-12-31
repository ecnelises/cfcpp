/* cf-test
purpose = "Instantiate a constexpr destructor that calls a cleanup member."
clauses = ["temp.inst"]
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
  constexpr ~List() { clear(); }
};
struct Item {
  int x = 42;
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
