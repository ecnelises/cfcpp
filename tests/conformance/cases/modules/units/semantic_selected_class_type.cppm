export module semantic_selected_class_type;
template<class T> struct Box {
  T value;
};
template<class T> int sz() { return sizeof(T); }
export inline int pick() { return sz<Box<int>>() + 38; }
