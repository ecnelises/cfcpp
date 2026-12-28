export module named.tpl;
export template<class T> struct Box {
  T x;
};
export int sum(Box<int> b) { return b.x; }
