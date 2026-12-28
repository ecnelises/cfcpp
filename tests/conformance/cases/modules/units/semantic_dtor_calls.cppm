export module semantic_dtor_calls;
export namespace api {
template<class T> struct Cell {
  T *ptr;
  ~Cell() { ++*ptr; }
};
template<class T> void end(Cell<T> *p) { p->~Cell<T>(); }
} // namespace api
