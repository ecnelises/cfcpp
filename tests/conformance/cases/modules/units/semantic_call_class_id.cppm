export module semantic_call_class_id;
export template<class T> struct Cell { T value; };
export template<class T> using Wrapped = Cell<Cell<T>>;
export template<class T> constexpr int bytes() { return sizeof(T); }
export template<class T> constexpr int size() {
  return bytes<Wrapped<T>>() + bytes<Cell<T> *>();
}
