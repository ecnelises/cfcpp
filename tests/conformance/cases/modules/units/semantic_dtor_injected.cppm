export module semantic_dtor_injected;
export namespace api {
template<class T> struct Cell {
  T *ptr;
  ~Cell() { ++*ptr; }
};
} // namespace api
