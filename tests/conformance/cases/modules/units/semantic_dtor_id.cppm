export module semantic_dtor_id;
export namespace api {
template<class T> struct Cell {
  T *ptr;
  ~Cell() { ++*ptr; }
};
template<class T> using Handle = Cell<T>;
} // namespace api
