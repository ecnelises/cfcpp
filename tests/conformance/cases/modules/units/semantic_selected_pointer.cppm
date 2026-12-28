export module semantic_selected_pointer;
template<class T> int size() { return int(sizeof(T)); }
export inline int call() { return size<const int *>() + 34; }
