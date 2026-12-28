export module semantic_dtor_qualified;
export namespace api {
template<class T> struct Cell {
  T *ptr;
  ~Cell() { ++*ptr; }
};
template<class T> void end(Cell<T> *p) { p->Cell<T>::~Cell<T>(); }
} // namespace api
