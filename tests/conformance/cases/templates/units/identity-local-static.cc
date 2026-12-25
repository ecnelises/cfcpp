namespace { enum Tag { tag }; }
template<class T> int serial() { static int n = 0; return ++n; }
template<class T> inline int count = 0;
template<class T> struct Instance { inline static int n = 0; };
template<class T> int tick() {
  return serial<T>() + ++count<T> + ++Instance<T>::n;
}
int peer() { return tick<Tag>() + tick<int>(); }
