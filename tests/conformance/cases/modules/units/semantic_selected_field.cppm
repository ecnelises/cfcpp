export module semantic_selected_field;
template<class T> int f(T n) { return n + 2; }
export struct Data {
  int x = f(40);
};
