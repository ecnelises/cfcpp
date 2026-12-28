export module semantic_selected_reference;
template<class T> int size() { return int(sizeof(T)); }
export inline int call() { return size<const int &>() + 38; }
