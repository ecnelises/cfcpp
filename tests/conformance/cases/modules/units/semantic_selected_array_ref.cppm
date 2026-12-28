export module semantic_selected_array_ref;
template<class T> int sz() { return sizeof(T); }
export inline int pick() { return sz<int (&)[3]>() + 30; }
