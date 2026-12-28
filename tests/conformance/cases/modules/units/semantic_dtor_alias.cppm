export module semantic_dtor_alias;
export namespace api {
template<class T> struct Cell {
  T *ptr;
  ~Cell() { ++*ptr; }
};
template<class T> using Handle = Cell<T>;
template<class T> void end(Cell<T> *p) { p->~Handle<T>(); }
} // namespace api
