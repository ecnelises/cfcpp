export module semantic_selected_deductions;
template<class T> int size(T) { return int(sizeof(T)); }
export inline int call() { return size(34) + size(short(10)) + 36; }
