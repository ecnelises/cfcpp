export module semantic_selected_hidden_type;
struct Secret {
  int i;
};
template<class T> int size() { return int(sizeof(T)); }
export inline int call() { return size<Secret>() + 38; }
